#include "Vtop.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include <common.h>
#include <host/npc-state.h>
#include <host/difftest.h>

#include <memory/paddr.h>

// ================  verilator setting  ==================
VerilatedContext* contextp = NULL;
VerilatedFstC* tfp = NULL;
Vtop* top; // make this available to hostcall

static void eval_and_step() {
    top->eval();
    contextp->timeInc(1);

    IFDEF(CONFIG_DUMP_WAVE, tfp->dump(contextp->time()));
}
void exec_once();
void sim_init() {
    contextp = new VerilatedContext;
    tfp = new VerilatedFstC;
    top = new Vtop;
    contextp->traceEverOn(true);
    top->trace(tfp, 0);
    tfp->open("dump.fst");

    // init clk
    top->clk = 1;

	// init the debug port
	top->debug_clk   = 0;
	top->debug_pc_en = 0;
	top->debug_pc    = -1;
	top->debug_reg_en  = 0;
	top->debug_reg_idx = -1;
	top->debug_reg     = -1;


    top->reset = 1;
    for (int i = 2; i > 0; i--) {exec_once();}
    top->reset = 0;

	// FIXME:
	IFDEF(CONFIG_DIFFTEST, update_cpu_state());
    Log("sim init done");
}
void sim_exit() {
    eval_and_step();
    tfp->close();
    delete top;
    delete tfp;
    delete contextp;
    Log("sim exit");
}
// ================  verilator setting end  ===============

void signal_spread_force(){
	top->debug_pc_en = 1;
	top->debug_clk   = 1;

	// if that is not PC-modify debug operation
	if(top->debug_pc == -1){
		top->debug_pc = top->PC;
	}

	top->eval();

	top->debug_pc_en = 0;
	top->debug_clk   = 0;
	top->debug_pc    = -1;
}

void exec_once(){
	// OLD PC
	eval_and_step();

    top->clk = 0;
    eval_and_step();

    top->clk = 1;
	top->eval(); // write new data, new PC (and spread the signal,decode, ALU-res ramdata...)
	// NEW PC
}

static void execute(uint64_t n){
    for (uint64_t i = n; i > 0; i --) {

        exec_once();

		// FIXME:
		// IFDEF(CONFIG_DIFFTEST,   update_cpu_state());
		// difftest_step(cc_info.PC, top->PC);

        if (npc_state.state != NPC_RUNNING){return;} 
    }
}

void cpu_exec(uint64_t n){

    switch (npc_state.state) {
        case NPC_END: case NPC_ABORT: case NPC_QUIT:
            printf("Program execution has ended. To restart the program, exit NPC and run again.\n");
            return;
        default: npc_state.state = NPC_RUNNING; // if NPC_STOP set NPC_RUNNING again
    }

    execute(n);

    switch (npc_state.state) {
        case NPC_STOP: printf("NPC stop\n"); break;
        case NPC_RUNNING: npc_state.state = NPC_STOP; break;

        case NPC_END: case NPC_ABORT:
            Log("npc: %s at pc = 0x%08x",
                (npc_state.state == NPC_ABORT ? (RED "ABORT" RESET) :
                (npc_state.halt_ret == 0 ? GREEN "HIT GOOD TRAP" RESET : RED "HIT BAD TRAP" RESET)),
                npc_state.halt_pc);
        // fall through
        case NPC_QUIT:;
    }
}
