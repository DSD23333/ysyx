#include "Vtop.h"
#include <common.h>

#include <isa.h>
#include <npc-utils/disasm.h>
#include <host/cc_info.h>
extern Vtop *top;

//NOTE: use cc_info carefully for the verilaor sim mechanism, only use for trace
//NOTE: use cc_info carefully for the verilaor sim mechanism, only use for trace
//NOTE: use cc_info carefully for the verilaor sim mechanism, only use for trace
info cc_info = {0};
void update_cc_info(bool can_stdout){
	cc_info.inst = top->inst;
	cc_info.PC   = top->PC;

#ifdef CONFIG_TRACE
	char *p = cc_info.disasm;
	p += sprintf(cc_info.disasm, "0x%08x: 0x%08x  ", cc_info.PC, cc_info.inst);
	disassemble(p, cc_info.disasm + sizeof(cc_info.disasm) - p, cc_info.PC, (uint8_t*)&cc_info.inst, 4);

	if(can_stdout) printf("%s\n",cc_info.disasm);
	log_write("%s\n", cc_info.disasm);
#endif
}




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
