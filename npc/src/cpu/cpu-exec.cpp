#include "Vtop.h"
#include "verilated.h"
#include "verilated_fst_c.h"
#include "Vtop___024root.h"


#include <common.h>
#include <host/npc-state.h>
#include <host/cc_info.h>
#include <host/difftest.h>

#include <memory/paddr.h>
#include <monitor/watchpoint.h>
#include <monitor/trace.h>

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


    // do some reset work
    top->clk = 1;
    top->reset = 1;
    for (int i = 2; i > 0; i--) {exec_once();}
    top->reset = 0;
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

static void check_wp(){
    int flag = update_wp();
    if(flag){
        if(npc_state.state != NPC_END && npc_state.state != NPC_ABORT){
            npc_state.state = NPC_STOP;
        }
    }
}

static void trace(){
	IFDEF(CONFIG_ITRACE, itrace());
	IFDEF(CONFIG_MTRACE, mtrace());
	IFDEF(CONFIG_FTRACE, ftrace());
}

void exec_once(){
	if (top->PC == 0x80000008) {
        top->debug_pc = 0x80000078;
        top->debug_pc_en = 1;

        top->debug_clk = 0;
        top->eval();

        top->debug_clk = 1;
        top->eval();

        top->debug_pc_en = 0;
        top->eval();

        top->debug_clk = 0;
        top->eval();
    }

	// OLD PC
	eval_and_step();

    top->clk = 0;
    eval_and_step();

    top->clk = 1;
	top->eval(); // write new data, new PC (and spread the signal,decode, ALU src...)
	// NEW PC
}

extern info cc_info;
static void execute(uint64_t n){
    for (uint64_t i = n; i > 0; i --) {

        exec_once();

		IFDEF(CONFIG_DIFFTEST,   update_cpu_state());
		difftest_step(cc_info.PC, top->PC);
		IFDEF(CONFIG_WATCHPOINT, check_wp());
		IFDEF(CONFIG_TRACE,      trace());
        if (npc_state.state != NPC_RUNNING){return;} 
    }
}
static void statistic(){}

void cpu_exec(uint64_t n){

    switch (npc_state.state) {
        case NPC_END: case NPC_ABORT: case NPC_QUIT:
            printf("Program execution has ended. To restart the program, exit NPC and run again.\n");
            return;
        default: npc_state.state = NPC_RUNNING; // if stop set running again
    }

    execute(n);

    switch (npc_state.state) {
        case NPC_STOP: printf("watchpoint may update, plz check\n"); break;
        case NPC_RUNNING: npc_state.state = NPC_STOP; break;

        case NPC_END: case NPC_ABORT:
            Log("npc: %s at pc = 0x%08x",
                (npc_state.state == NPC_ABORT ? (RED "ABORT" RESET) :
                (npc_state.halt_ret == 0 ? GREEN "HIT GOOD TRAP" RESET : RED "HIT BAD TRAP" RESET)),
                npc_state.halt_pc);
        // fall through
        case NPC_QUIT: statistic();
    }
}
