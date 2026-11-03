#include "Vtop.h"
#include <common.h>
#include <isa.h>

extern Vtop *top;

// NOTE:
// every inst later cpu.reg will be the res of old pc
// and cpu.pc will be the dnpc of old pc
CPU_state cpu = {0};

void update_cpu_state(){
	cpu.pc = top->PC;
	for(int i = 0; i < MUXDEF(CONFIG_RVE, 16, 32); i++){
		cpu.gpr[i] = top->registers[i];
	}
}
