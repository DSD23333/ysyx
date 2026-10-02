#include "Vtop.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include <cstdio>

#include <generated/autoconf.h>
#include <memory/mem.h>
#include <color.h>
#include <utils.h>

VerilatedContext* contextp = NULL;
VerilatedFstC* tfp = NULL;
Vtop* top; // make this available to Esystem.cpp

static void step_and_dump_wave() {
    top->eval();
    contextp->timeInc(1);

#if defined CONFIG_DUMP_WAVE
    tfp->dump(contextp->time());
#endif
}


#define NEED_BREAK 1
void exec_once(){
    // ============== OLD CLK CC ENDING ==========
    top->clk = 1;
    top->eval(); // NextPC -> PC data -> GPR RAM  new_inst decoding

    // ============== NEW CLK CC =================
    if(Esystem_check() == NEED_BREAK) return;

    step_and_dump_wave();

    top->clk = 0;

    step_and_dump_wave();
}

static void execute(uint64_t n){
    for (;n > 0; n --) {
        exec_once();
        if (npc_state.state != NPC_RUNNING){
            return;
        } 
    }
}

void sim_init() {
    contextp = new VerilatedContext;
    tfp = new VerilatedFstC;
    top = new Vtop;
    contextp->traceEverOn(true);
    top->trace(tfp, 0);
    tfp->open("dump.fst");


    // do some reset work
    top->clk = 0; // set 0 for a while
    top->rst = 1;
    execute(2);
    top->rst = 0;
    printf(BLUE "sim init done\n" RESET);
}

void sim_exit() {
    step_and_dump_wave();
    tfp->close();
    delete top;
    delete tfp;
    delete contextp;
    printf(BLUE "sim exit\n" RESET);
}

static void statistic(){

}

void cpu_exec(uint64_t n){

    switch (npc_state.state) {
        case NPC_END: case NPC_ABORT: case NPC_QUIT:
            printf("Program execution has ended. To restart the program, exit NPC and run again.\n");
            return;
        default: npc_state.state = NPC_RUNNING; // if stop set running
    }

    execute(n);

    switch (npc_state.state) {
        case NPC_STOP: printf("watchpoint may update, or we enter a dead loop, plz check\n"); break;
        case NPC_RUNNING: npc_state.state = NPC_STOP; break;

        case NPC_END: case NPC_ABORT:
                          printf("npc end/abort\n");
            // Log("npc: %s at pc = " FMT_WORD,
            //     (npc_state.state == NPC_ABORT ? ANSI_FMT("ABORT", ANSI_FG_RED) :
            //         (npc_state.halt_ret == 0 ? ANSI_FMT("HIT GOOD TRAP", ANSI_FG_GREEN) :
            //          ANSI_FMT("HIT BAD TRAP", ANSI_FG_RED))),
            //     npc_state.halt_pc);
            // fall through
        case NPC_QUIT: statistic();
    }
}

//TODO: 
// return is_bad_trap();
