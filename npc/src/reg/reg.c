#include <Vtop.h>
#include <cpu/cpu.h>
#include <reg/reg.h>

// TODO: provide info for gdb to cover the reg value when debuging
extern Vtop* top;

void debug_write_pc(uint32_t data){
	top->debug_pc_en = 1;
	top->debug_pc    = data;
	top->debug_clk   = 1;
	
	top->eval();

	top->debug_clk   = 0;
	top->debug_pc    = -1;
	top->debug_pc_en = 0;

	top->eval();
}


void debug_write_reg(uint32_t data, uint32_t idx){
	top->debug_reg_en  = 1;
	top->debug_reg     = data;
	top->debug_reg_idx = idx;
	top->debug_clk     = 1;
	
	top->eval();

	top->debug_clk     = 0;
	top->debug_reg     = -1;
	top->debug_reg_idx = -1;
	top->debug_reg_en  = 0;

	top->eval();
}


void debug_write_csr(csr_debug_pack_t pack){
	top->debug_csr_en  = 1;
	top->debug_clk     = 1;

	top->csr_pack[0] = pack.mstatus;
	top->csr_pack[1] = pack.mepc;
	top->csr_pack[2] = pack.mcause;
	top->csr_pack[3] = pack.mtvec;
	
	top->eval();

	top->debug_clk     = 0;
	top->debug_csr_en  = 0;

	top->eval();
}
