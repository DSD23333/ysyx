#include "verilated.h"
#include "verilated_fst_c.h"
#include "Vtop.h"
#include <cstdint>
#include <cstdio>

VerilatedContext* contextp = NULL;
VerilatedFstC* tfp = NULL;
static Vtop* top;

// we set mem like nemu, we init with 0
uint8_t rom[0x8000000] __attribute((aligned(4096))) = {0};
uint8_t ram[0x8000000] __attribute((aligned(4096))) = {0};

IData rom_read(CData clk, CData rst,IData to_cpp_Rd_addr){
    static IData inst = 0; // init with 0
    if(!clk){
        if(rst){
            inst = 0;
            inst += (uint32_t)rom[0] << 0;
            inst += (uint32_t)rom[1] << 8;
            inst += (uint32_t)rom[2] << 16;
            inst += (uint32_t)rom[3] << 24;
        }
        else{
            inst = 0;
            inst += (uint32_t)rom[to_cpp_Rd_addr + 0] << 0;
            inst += (uint32_t)rom[to_cpp_Rd_addr + 1] << 8;
            inst += (uint32_t)rom[to_cpp_Rd_addr + 2] << 16;
            inst += (uint32_t)rom[to_cpp_Rd_addr + 3] << 24;
        }
    }
    return inst;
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

void cc(int step){
    while (step) {
        top->clk = 0;
        step_and_dump_wave();
        top->from_cpp_Inst = rom_read(top->clk, top->rst, top->PC);

        top->clk = 1;
        step_and_dump_wave();
        top->from_cpp_Inst = rom_read(top->clk, top->rst, top->PC);

        step --;
    }
}


// =================== main =============================
int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    char file_path[] = "mem/cpp/sum.bin";
    bin_read(file_path, rom);
    sim_init();

    top->clk = 1; // set 1 for a while
    top->rst = 1;
    cc(3);
    top->rst = 0;

    cc(6100);

    sim_exit();
}
