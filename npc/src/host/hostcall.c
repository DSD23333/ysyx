#include "Vtop.h"
#include <Vtop__Dpi.h>
#include <host/npc-state.h>
#include <monitor/gdb/gdb.h>
#include <common.h>

extern Vtop* top;
extern bp_t* last_bp;

// ebreak_pc is pass in DPI
void host_ebreak(uint32_t ebreak_pc){
    if(top->reset == 0) {
		last_bp = is_bp(ebreak_pc);
		if(last_bp != NULL){

			npc_state.state = NPC_STOP;

		}
		else {

        	npc_state.state = NPC_END;

		}

        npc_state.halt_pc  = ebreak_pc;
        npc_state.halt_ret = top->registers[10];
    }
}

void assert_irq(){
	Log(RED "npc cpu core hit assert for invaild inst type!!" RESET);
	set_npc_state(NPC_ABORT, top->PC, 1);
}
