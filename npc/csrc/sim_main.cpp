#include "verilated.h"
#include "verilated_fst_c.h"
#include "Vtop.h"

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

void cc(int step){
    while (step) {
        top->clk = 0;
        step_and_dump_wave();

        top->clk = 1;
        step_and_dump_wave();

        step --;
    }
}


int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    sim_init();

    top->clk = 1;
    top->rst = 1;
    cc(2);
    top->rst = 0;

    cc(6100);

    sim_exit();
}
