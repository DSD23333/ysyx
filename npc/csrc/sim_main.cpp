#include "Vtop.h"
#include "verilated.h"
// #include "verilated_fst_c.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <memory.h>

int main(int argc, char** argv) {

    Verilated::mkdir("logs");
    const std::unique_ptr<VerilatedContext> contextp{new VerilatedContext};

    contextp->debug(0);
    contextp->threads(1);
    contextp->randReset(2);
    contextp->traceEverOn(true);
    contextp->commandArgs(argc, argv);

    const std::unique_ptr<Vtop> top{new Vtop{contextp.get(), "TOP"}};

    // VerilatedFstC* tfp = new VerilatedFstC;
    // top->trace(tfp, 99);  // Trace 99 levels of hierarchy (or see below)
    // tfp->dumpvars(1, "t");  // trace 1 level under "t"
    // tfp->open("logs/my.fst");


    int i;
    for (int i = 0; i < 10; i++) {
      int a = rand() & 1;
      int b = rand() & 1;

      top->a = a;
      top->b = b;

      contextp->timeInc(1);
      // tfp->dump(contextp->time());
      top->eval();

      printf("a = %d, b = %d, f = %d\n", a, b, top->f);
      assert(top->f == (a ^ b));
    }

    // tfp->close();
    top->final();

#if VM_COVERAGE
    Verilated::mkdir("logs");
    contextp->coveragep()->write("logs/coverage.dat");
#endif

    // Final simulation summary
    contextp->statsPrintSummary();

    return 0;
}
