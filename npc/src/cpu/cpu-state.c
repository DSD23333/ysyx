#include "Vtop.h"
#include <common.h>
#include <isa/isa.h>

extern Vtop *top;

CPU_state cpu = {0};

// NOTE: call me after exec_once
void update_cpu_state(){
	cpu.pc = top->PC;
	for(int i = 0; i < MUXDEF(CONFIG_RVE, 16, 32); i++){
		cpu.gpr[i] = top->registers[i];
	}
	// TODO: add csr state
}
