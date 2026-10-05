#include "Vtop.h"
#include <common.h>
extern Vtop *top;

uint32_t inst = 0;
char disasm_buf[32] = {0};

void disassemble(char *str, int size, uint64_t pc, uint8_t *code, int nbyte);
void get_disasm(bool can_stdout){
	inst = top->inst;
	disassemble(disasm_buf, 32, top->PC, (uint8_t*)&inst, 4);
	if(can_stdout) printf("0x%08x: 0x%08x   %s\n",top->PC, inst, disasm_buf);
	log_write("0x%08x: 0x%08x   %s\n",top->PC, inst, disasm_buf);
}
