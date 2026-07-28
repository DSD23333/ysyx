#include <nvboard.h>
#include <Vtop.h>
#include <unistd.h>

// static TOP_NAME dut;
// void nvboard_bind_all_pins(TOP_NAME* top);

// look at above, there is no var set as TOP_NAME
// it is there just for void nvboard_bind_all_pins
// since there is no h for auto_bind.cpp

// better code here:
static Vtop top;
void nvboard_bind_all_pins(Vtop* top);


static void single_cycle() {
  top.clk = 0; top.eval();
  top.clk = 1; top.eval();
}

static void reset(int n) {
  top.rst = 1;
  while (n -- > 0) single_cycle();
  top.rst = 0;
}

int main() {
  nvboard_bind_all_pins(&top);
  nvboard_init();

  reset(10);

  while(1) {
    nvboard_update();
    single_cycle();
    
    // sleep(1);
  }
}
