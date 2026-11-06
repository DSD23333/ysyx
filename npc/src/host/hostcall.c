#include "Vtop.h"
#include <Vtop__Dpi.h>
#include <host/npc-state.h>
#include <monitor/gdb/gdb.h>

extern Vtop* top;

void host_ebreak(){
    if(top->reset == 0) {
		bp_t *bp = is_bp(top->PC);
		if(bp != NULL){
			npc_state.state = NPC_STOP;
			reset_old_inst(bp);
		}
		else {
        	npc_state.state = NPC_END;
		}

        npc_state.halt_pc = top->PC;
        npc_state.halt_ret = top->registers[10];
    }
}
