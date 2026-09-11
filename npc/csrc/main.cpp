#include "Vtop.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include <cstdio>
#include <mem.h>
#include <Esystem.h>

VerilatedContext* contextp = NULL;
VerilatedFstC* tfp = NULL;
static Vtop* top;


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
void cc(int step){
    static int count = 0;
    while (step != -1 ? step : 1) {
        // ============== OLD CLK CC ENDING ==========
        top->clk = 1;
        top->eval(); // NextPC -> PC data -> GPR RAM  new_inst decode

        // ============== NEW CLK CC =================
        if(top->rst == 0 && Esystem_flag != 0) {
            printf("trap happened, cc loop break at %d\n", count);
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
    char file_path[] = "mem/cpp/sum_ebreak.bin";
    init_mem(file_path);
    sim_init();

    top->clk = 0; // set 0 for a while
    top->rst = 1;
    cc(2);
    top->rst = 0;

    cc(6100);

    sim_exit();
}
