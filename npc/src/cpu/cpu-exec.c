#include "Vtop.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include <common.h>
#include <host/npc-state.h>
#include <host/difftest.h>
#include <monitor/gdb/gdb.h>

#include <cpu/cpu_state.h>
#include <memory/paddr.h>
#include <reg/reg.h>
#include <device/device.h>

// ================  verilator setting  ==================
VerilatedContext* contextp = NULL;
VerilatedFstC* tfp = NULL;
Vtop* top; // make this available to hostcall

static void eval_and_step() {
    top->eval();

#ifdef CONFIG_DUMP_WAVE
    contextp->timeInc(1);
    tfp->dump(contextp->time();
#endif
}

void exec_once();
void sim_init() {
    contextp = new VerilatedContext;
    tfp = new VerilatedFstC;
    top = new Vtop;
#ifdef CONFIG_DUMP_WAVE
    contextp->traceEverOn(true);
    top->trace(tfp, 0);
    tfp->open("dump.fst");
#endif

    // init clk
    // top->clk = 1;
    top->clk = 0;

	// init the debug port
	top->debug_clk     =  0;

	top->debug_pc_en   =  0;
	top->debug_pc      = -1;

	top->debug_reg_en  =  0;
	top->debug_reg_idx = -1;
	top->debug_reg     = -1;

	top->debug_csr_en  =  0;


    top->reset = 1;
    for (int i = 2; i > 0; i--) {exec_once();} // dont use "execute(2)"
    top->reset = 0;

	IFDEF(CONFIG_DIFFTEST, update_cpu_state());
    Log("sim init done");
}
void sim_exit() {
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

	top->eval(); // this is improtant
}


void exec_once() {
    top->clk = 0;
    eval_and_step();

    top->clk = 1;
    eval_and_step();
}


static void execute(uint64_t n){
    for (uint64_t i = n; i > 0; i --) {

		IFDEF(CONFIG_DIFFTEST, uint32_t pc = top->PC);

        exec_once();

		IFDEF(CONFIG_DIFFTEST,   update_cpu_state());
		IFDEF(CONFIG_DIFFTEST, difftest_step(pc, top->PC));

        if (npc_state.state != NPC_RUNNING){return;} 
        IFDEF(CONFIG_DEVICE, device_update());
    }
}

void cpu_exec(uint64_t n){

	printf("[ npc ] cpu exe at [0x%08x]\n", top->PC);

    switch (npc_state.state) {
        case NPC_END: case NPC_ABORT: case NPC_QUIT:
            printf("Program execution has ended. To restart the program, exit NPC and run again.\n");
            return;
        default: npc_state.state = NPC_RUNNING; // if NPC_STOP set NPC_RUNNING again
    }

    execute(n);

    switch (npc_state.state) {
		case NPC_STOP:
			{
				printf("NPC stop at[0x%08x] fot bp or wp\n", npc_state.halt_pc);

				// bp logic
				extern bp_t *last_bp;
				if(last_bp != NULL) {
					last_bp = NULL; // reset 
				}

				// wp logic
				extern wp_t *last_wp;
				if(last_wp != NULL) {
					// NOTE: do not reset last_wp here but in [ npc_wp_hit ]
					debug_write_pc(npc_state.halt_pc); // reset pc of load inst
				}
				
				break;
			}
        case NPC_RUNNING: npc_state.state = NPC_STOP; break;

        case NPC_END:
		case NPC_ABORT:
            Log("npc: %s at pc = 0x%08x",
                (npc_state.state == NPC_ABORT ? (RED "ABORT" RESET) :
                (npc_state.halt_ret == 0 ? GREEN "HIT GOOD TRAP" RESET : RED "HIT BAD TRAP" RESET)),
                npc_state.halt_pc);
        // fall through
        case NPC_QUIT:;
    }
}
