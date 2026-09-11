#include "verilated.h"
#include "verilated_fst_c.h"
#include "Vtop.h"
#include "svdpi.h"
#include "Vtop__Dpi.h"
#include <cstdint>
#include <cstdio>

VerilatedContext* contextp = NULL;
VerilatedFstC* tfp = NULL;
static Vtop* top;

// we set mem like nemu, we init with 0
uint8_t rom[0x8000000] __attribute((aligned(4096))) = {0};
uint8_t ram[0x8000000] __attribute((aligned(4096))) = {0};

IData rom_read(CData rst,IData PC){
    static IData inst = 0; // init with 0
        if(rst){
            inst = 0;
            inst += (uint32_t)rom[0] << 0;
            inst += (uint32_t)rom[1] << 8;
            inst += (uint32_t)rom[2] << 16;
            inst += (uint32_t)rom[3] << 24;
        }
        else{
            inst = 0;
            inst += (uint32_t)rom[PC + 0] << 0;
            inst += (uint32_t)rom[PC + 1] << 8;
            inst += (uint32_t)rom[PC + 2] << 16;
            inst += (uint32_t)rom[PC + 3] << 24;
        }
    return inst;
}
IData ram_read(CData MemOp, IData Addr){
    IData DataOut = 0;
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
void ram_write(CData clk, CData WrEn, CData MemOP, IData DataIn, IData Addr){
    if(clk){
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
}

void bin_read(char *filename, uint8_t *mem){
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

void step_and_dump_wave() {
    top->eval();
    contextp->timeInc(1);
    tfp->dump(contextp->time());
}

void sim_init() {
    contextp = new VerilatedContext;
    tfp = new VerilatedFstC;
    top = new Vtop;
    contextp->traceEverOn(true);
    top->trace(tfp, 0);
    tfp->open("dump.fst");
}

void sim_exit() {
    step_and_dump_wave();
    tfp->close();
    delete top;
    delete tfp;
    delete contextp;
}

static int Esystem_flag = 0;
void Esystem_handle(char Esystem){
    switch (Esystem) {
        case 0x01: {
                       Esystem_flag = 1; // ecall
                       printf("Esystem_flag = %d, ecall trigers\n", Esystem_flag);
                       break;
                   }
        case 0x02: {
                       Esystem_flag = 2; //ebreak
                       printf("Esystem_flag = %d, ebreak trigers\n", Esystem_flag);
                       break;
                   }
        default: Esystem_flag = 0;
    }
}


void cc(int step){
    static int count = 0;
    while (step != -1 ? step : 1) {
        // ============== OLD CLK CC ENDING ==========
        top->clk = 1;
        top->eval(); // NextPC -> PC, data -> GPR

        // ============== NEW CLK CC =================
        top->from_cpp_Inst = rom_read(top->rst, top->PC); // mem read, fetch inst
        top->eval(); // decode inst and gen Contr signal, then ALU gen output (ebreak happen in decode)
        if(top->rst == 0 && Esystem_flag != 0) {
            printf("trap happened, cc loop break at %d\n", count);
            break;
        }

        top->from_cpp_DataOut = ram_read(top->MemOP, top->Result);          // mem read
        ram_write(top->clk, top->MemWr, top->MemOP, top->rs2, top->Result); // mem write

        step_and_dump_wave();

        top->clk = 0;
        step_and_dump_wave();

        count ++;
        if(step != -1) step --;
    }
}


// =================== main =============================
int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    char file_path[] = "mem/cpp/sum_ebreak.bin";
    bin_read(file_path, rom);
    bin_read(file_path, ram);
    sim_init();

    top->clk = 0; // set 0 for a while
    top->rst = 1;
    cc(2);
    top->rst = 0;

    cc(-1);

    sim_exit();
}
