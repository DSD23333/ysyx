#include "Vtop.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include <cstdio>
#include <generated/autoconf.h>
#include <memory/mem.h>
#include <Esystem.h>
#include <color.h>

VerilatedContext* contextp = NULL;
VerilatedFstC* tfp = NULL;
Vtop* top; // make this available to Esystem.cpp


void step_and_dump_wave() {
    top->eval();
    contextp->timeInc(1);


    //TODO: use macro in Kconfig to open this
    // tfp->dump(contextp->time());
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


#define NEED_BREAK 1
void cc(int step){
    while (step != -1 ? step : 1) {
        // ============== OLD CLK CC ENDING ==========
        top->clk = 1;
        top->eval(); // NextPC -> PC data -> GPR RAM  new_inst decoding

        // ============== NEW CLK CC =================
        if(Esystem_check() == NEED_BREAK){break;}

        step_and_dump_wave();

        top->clk = 0;

        step_and_dump_wave();

        if(step != -1) step --;
    }
}


// =================== main =============================
// int main(int argc, char** argv) {
//     Verilated::commandArgs(argc, argv);
//
//     load_img(argv[1]);
//     sim_init();
//
//     top->clk = 0; // set 0 for a while
//     top->rst = 1;
//     cc(2);
//     top->rst = 0;
//
//     printf(GREEN "start to run the program\n" RESET);
//     cc(-1);
//
//     sim_exit();
//     return is_bad_trap();
// }






void init_monitor(int, char *[]);
void engine_start();
int is_exit_status_bad();

int main(int argc, char *argv[]) {
  init_monitor(argc, argv);
  engine_start();
  return is_exit_status_bad();
}








