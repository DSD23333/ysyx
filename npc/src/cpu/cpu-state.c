#include "Vtop.h"
#include <Vtop___024root.h>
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

	cpu.csr[IDX_MSTATUS] = top->rootp->top__DOT__i_CSR__DOT__mstatus;
	cpu.csr[IDX_MEPC   ] = top->rootp->top__DOT__i_CSR__DOT__mepc   ;
	cpu.csr[IDX_MCAUSE ] = top->rootp->top__DOT__i_CSR__DOT__mcause ;
	cpu.csr[IDX_MTVEC  ] = top->rootp->top__DOT__i_CSR__DOT__mtvec  ;
	// TODO: add csr state
}
