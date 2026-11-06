#include <Vtop__Dpi.h>
#include <Vtop.h>

#include <common.h>
#include <device/device.h>
#include <memory/paddr.h>
#include <device/mmio.h>

extern Vtop* top;
static uint8_t rom [CONFIG_MSIZE] __attribute((aligned(4096))) = {0};
static uint8_t pmem[CONFIG_MSIZE] __attribute((aligned(4096))) = {0};

static long bin_read(char *filename, uint8_t *mem){
    FILE *f = fopen(filename, "r");
    if(f == NULL){printf("file open error\n");assert(0);};
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if(size > CONFIG_MSIZE){
        printf("buf too small\n");
        assert(0);
    }
    size_t read_size = fread(mem, 1, size, f);
    if(read_size != size){
        printf("error in bin reading\n");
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
    Addr -= CONFIG_MBASE;
    if((uint32_t)Addr > CONFIG_MSIZE){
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
    	addr, PMEM_LEFT, PMEM_RIGHT, top->PC);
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
    return mmio_read(addr, len);
    out_of_bound(addr);
    return 0;
}

void paddr_write(paddr_t addr, int len, word_t data) {
    if (likely(in_pmem(addr))) { pmem_write(addr, len, data); return; }
    mmio_write(addr, len, data);
}


//NOTE: this is comb logic in RTL, so we need range checker
word_t DPI_paddr_read(paddr_t addr, int len) {
	if(BITS(top->inst, 6, 0) == 0b0000011){
		return paddr_read(addr, len);
	}
	else {
		return 0;
	}
}
void DPI_paddr_write(paddr_t addr, int len, word_t data) {
	paddr_write(addr, len, data);
}


// NOTE: this is for gdb read/write mem
void debug_mem_read(size_t addr, size_t len, void* val){
	addr -= CONFIG_MBASE;
    memcpy(val, pmem + addr, len);
}
void debug_mem_write(size_t addr, size_t len, void* val){
	addr -= CONFIG_MBASE;
    memcpy(pmem + addr, val, len);
}
