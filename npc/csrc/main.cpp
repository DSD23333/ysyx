#include "Vtop.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include <cstdio>
#include <mem.h>
#include <Esystem.h>
#include <color.h>

VerilatedContext* contextp = NULL;
VerilatedFstC* tfp = NULL;
Vtop* top; // make this available to Esystem.cpp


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


extern int Esystem_flag;
extern int ret;
void cc(int step){
    static int count = 0;
    while (step != -1 ? step : 1) {
        // ============== OLD CLK CC ENDING ==========
        top->clk = 1;
        top->eval(); // NextPC -> PC data -> GPR RAM  new_inst decode

        // ============== NEW CLK CC =================
        if(top->rst == 0 && Esystem_flag != 0) {
            printf(YELLOW "trap happened, break at %08x\n" RESET, top->PC);
            printf(YELLOW "====================================\n" RESET);
            if(ret != 0) {
                printf(RED"HIT BAD TRAP\n" RESET);

            }else {
                printf(GREEN"HIT GOOD TRAP\n" RESET);
            }
            break;
        }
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

    init_mem(argv[1]);
    sim_init();

    top->clk = 0; // set 0 for a while
    top->rst = 1;
    cc(2);
    top->rst = 0;

    cc(6100);

    sim_exit();
}
