#include "Vtop.h"
#include <Vtop__Dpi.h>

#include <host/npc-state.h>


extern Vtop* top;
enum {ECALL=1, EBREAK};

void Esystem(char flag){

    if(top->reset == 0 && flag != 0) {
        if(flag == EBREAK){
            npc_state.state = NPC_END;
            npc_state.halt_pc = top->PC;

            if(top->registers[10] != 0){
                npc_state.halt_ret = 1;
            }else {
                npc_state.halt_ret = 0;
            }
        }
    }
}
