#include <Vtop__Dpi.h>
#include "svdpi.h"

#include <common.h>
#include <host/cc_info.h>
#include <device/device.h>
#include <memory/mem.h>

static uint8_t rom[CONFIG_MSIZE] __attribute((aligned(4096))) = {0};
static uint8_t pmem[CONFIG_MSIZE] __attribute((aligned(4096))) = {0};

static long bin_read(char *filename, uint8_t *mem){
    FILE *f = fopen(filename, "r");
    if(f == NULL){printf("file open error\n");assert(0);};
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if(size > CONFIG_MSIZE){
        printf("buf too small\n");
        fclose(f);
        assert(0);
    }
    size_t read_size = fread(mem, 1, size, f);
    if(read_size != size){
        printf("error in bin reading\n");
        fclose(f);
        assert(0);
    }
    fclose(f);
	return size;
}

long load_img(char *filename){
	long size = 0;
    size = bin_read(filename, rom);
    size = bin_read(filename, pmem);
    Log("load img [%s] done", filename);
	return size;
}




uint8_t* guest_to_host(uint32_t paddr) { return pmem + paddr - CONFIG_MBASE; }
paddr_t  host_to_guest(uint8_t *haddr) { return haddr - pmem + CONFIG_MBASE; }













uint32_t rom_read(uint32_t Addr){
    Addr -= CONFIG_MBASE; // note: 7 zero here
    if((uint32_t)Addr > CONFIG_MSIZE){ // note: 6 zero here
        return 0;
    }

    uint32_t inst = 0;
        inst += (uint32_t)rom[Addr + 0] << 0;
        inst += (uint32_t)rom[Addr + 1] << 8;
        inst += (uint32_t)rom[Addr + 2] << 16;
        inst += (uint32_t)rom[Addr + 3] << 24;
    return inst;
}



static void out_of_bound(paddr_t addr) {
  panic("address = " FMT_PADDR " is out of bound of pmem [" FMT_PADDR ", " FMT_PADDR "] at pc = " FMT_WORD,
      addr, PMEM_LEFT, PMEM_RIGHT, cc_info.PC);
}


static word_t pmem_read(paddr_t addr, int len) {
  word_t ret = host_read(guest_to_host(addr), len);
  return ret;
}
static void pmem_write(paddr_t addr, int len, word_t data) {
  host_write(guest_to_host(addr), len, data);
}


word_t paddr_read(paddr_t addr, int len) {
    if (likely(in_pmem(addr))) return pmem_read(addr, len);
	// TODO: device and comb logic check error
    // return mmio_read(addr, len);
    // out_of_bound(addr);
    return 0;
}

void paddr_write(paddr_t addr, int len, word_t data) {
    if (likely(in_pmem(addr))) { pmem_write(addr, len, data); return; }
    // mmio_write(addr, len, data);
}
// NOTE: warp needed, otherwise ld error
word_t DPI_paddr_read(paddr_t addr, int len) {
	return paddr_read(addr, len);
}


void ram_write(svBit WrEn, char MemOP, uint32_t DataIn, uint32_t Addr){
    if(WrEn){
        if(Addr == SERIAL_PORT){
            putc((char)DataIn, stdout);
            return;
        }

        Addr -= CONFIG_MBASE; //NOTE: conv to cpp array[idx]

            switch (MemOP) {
                case 0b000:{
                               pmem[Addr] = (uint8_t)(uint32_t)DataIn;
                               break;
                           }
                case 0b001:{
                               pmem[Addr + 0] = (uint8_t) ((uint32_t)DataIn >> 0);
                               pmem[Addr + 1] = (uint8_t) ((uint32_t)DataIn >> 8);
                               break;
                           }
                case 0b010:{
                               pmem[Addr + 0] = (uint8_t) ((uint32_t)DataIn >> 0);
                               pmem[Addr + 1] = (uint8_t) ((uint32_t)DataIn >> 8);
                               pmem[Addr + 2] = (uint8_t) ((uint32_t)DataIn >> 16);
                               pmem[Addr + 3] = (uint8_t) ((uint32_t)DataIn >> 24);
                               break;
                           }
                default:;
            }
        
    }
}

