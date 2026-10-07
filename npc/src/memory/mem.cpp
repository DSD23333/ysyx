#include <Vtop__Dpi.h>
#include "svdpi.h"

#include <common.h>
#include <device/device.h>

static uint8_t rom[CONFIG_MEM_SIZE] __attribute((aligned(4096))) = {0};
static uint8_t ram[CONFIG_MEM_SIZE] __attribute((aligned(4096))) = {0};

uint8_t* guest_to_host(uint32_t paddr) { return ram + paddr - CONFIG_MEM_START; }

//TODO: set mem range in Kconfig
uint32_t host_ram_read(uint32_t addr){
	uint32_t res = 0;
	uint32_t array_addr = addr - CONFIG_MEM_START;
	if(!(array_addr>=0&&array_addr<CONFIG_MEM_SIZE) )return-1;

    res += (uint32_t)ram[(array_addr) + 0] << 0;
    res += (uint32_t)ram[(array_addr) + 1] << 8;
    res += (uint32_t)ram[(array_addr) + 2] << 16;
    res += (uint32_t)ram[(array_addr) + 3] << 24;
    return res;
}
void scan_mem(int num, uint32_t addr){
    for(int i =0; i < num; i++){
        printf("0x%08x: %08x\n", addr+i*4, host_ram_read(addr + i * 4));
    }
}

uint32_t rom_read(uint32_t Addr){
    Addr -= CONFIG_MEM_START; // note: 7 zero here
    if((uint32_t)Addr > CONFIG_MEM_SIZE){ // note: 6 zero here
        return 0;
    }

    uint32_t inst = 0;
        inst += (uint32_t)rom[Addr + 0] << 0;
        inst += (uint32_t)rom[Addr + 1] << 8;
        inst += (uint32_t)rom[Addr + 2] << 16;
        inst += (uint32_t)rom[Addr + 3] << 24;
    return inst;
}

uint32_t ram_read(char MemOp, uint32_t Addr){
    if(Addr == RTC_ADDR){
        return get_time(0);

    }else if (Addr == RTC_ADDR + 4) {
        return get_time(1);
    }


    Addr -= CONFIG_MEM_START;
    if((uint32_t)Addr > CONFIG_MEM_SIZE){
        return 0;
    }

    uint32_t DataOut = 0;
    uint16_t tmp = 0;
    switch (MemOp) {
        case 0b000:{ // lb
                       DataOut = (int32_t)(int8_t)ram[Addr];
                       break;
                   }
        case 0b001:{ // lh
                       tmp += (uint8_t)ram[Addr];
                       tmp += (uint8_t)ram[Addr + 1] << 8;
                       DataOut = (int32_t)(int16_t)tmp;
                       break;
                   }
        case 0b010:{ // lw
                       DataOut += (uint32_t)ram[Addr + 0] << 0;
                       DataOut += (uint32_t)ram[Addr + 1] << 8;
                       DataOut += (uint32_t)ram[Addr + 2] << 16;
                       DataOut += (uint32_t)ram[Addr + 3] << 24;
                       break;
                   }
        case 0b100:{ // lbu
                       DataOut = (uint32_t)(uint8_t)ram[Addr];
                       break;
                   }
        case 0b101:{ // lhu
                       tmp += (uint8_t)ram[Addr];
                       tmp += (uint8_t)ram[Addr + 1] << 8;
                       DataOut = (uint32_t)(uint16_t)tmp;
                       break;
                   }

        default: DataOut = 0;
    }
    return DataOut;
}
void ram_write(svBit WrEn, char MemOP, uint32_t DataIn, uint32_t Addr){
    if(WrEn){
        if(Addr == SERIAL_PORT){
            putc((char)DataIn, stdout);
            return;
        }

        Addr -= CONFIG_MEM_START; //NOTE: conv to cpp array[idx]

            switch (MemOP) {
                case 0b000:{
                               ram[Addr] = (uint8_t)(uint32_t)DataIn;
                               break;
                           }
                case 0b001:{
                               ram[Addr + 0] = (uint8_t) ((uint32_t)DataIn >> 0);
                               ram[Addr + 1] = (uint8_t) ((uint32_t)DataIn >> 8);
                               break;
                           }
                case 0b010:{
                               ram[Addr + 0] = (uint8_t) ((uint32_t)DataIn >> 0);
                               ram[Addr + 1] = (uint8_t) ((uint32_t)DataIn >> 8);
                               ram[Addr + 2] = (uint8_t) ((uint32_t)DataIn >> 16);
                               ram[Addr + 3] = (uint8_t) ((uint32_t)DataIn >> 24);
                               break;
                           }
                default:;
            }
        
    }
}

static long bin_read(char *filename, uint8_t *mem){
    FILE *f = fopen(filename, "r");
    if(f == NULL){printf("file open error\n");assert(0);};
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if(size > CONFIG_MEM_SIZE){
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
    size = bin_read(filename, ram);
    Log("load img [%s] done", filename);
	return size;
}
