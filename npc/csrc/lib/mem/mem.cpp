
// note: DPI func cant be static?
#include <Vtop__Dpi.h>
#include "svdpi.h"

#include <cstdint>
#include <cstdio>
#include <assert.h>


// we set mem like nemu, we init with 0
static uint8_t rom[0x8000000] __attribute((aligned(4096))) = {0};
static uint8_t ram[0x8000000] __attribute((aligned(4096))) = {0};

uint32_t rom_read(uint32_t addr){
    uint32_t inst = 0;
        inst += (uint32_t)rom[addr + 0] << 0;
        inst += (uint32_t)rom[addr + 1] << 8;
        inst += (uint32_t)rom[addr + 2] << 16;
        inst += (uint32_t)rom[addr + 3] << 24;
    return inst;
}

uint32_t ram_read(char MemOp, uint32_t Addr){
    uint32_t DataOut = 0;
    uint16_t tmp = 0;
    // debug: add range statement since this is a comb logic and IN C CODE.
    if((uint32_t)Addr > 0x8000000){
        return 0;
    }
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

static void bin_read(char *filename, uint8_t *mem){
    FILE *f = fopen(filename, "r");
    if(f == NULL){printf("file open error\n");assert(0);};
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if(size > 0x8000000){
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
}

void init_mem(char *filename){
    bin_read(filename, rom);
    bin_read(filename, ram);
}
