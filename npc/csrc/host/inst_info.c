#include "Vtop.h"
#include <common.h>
extern Vtop *top;

uint32_t inst = 0;
char disasm_buf[CONFIG_INST_BUF_SIZE] = {0};

void disassemble(char *str, int size, uint64_t pc, uint8_t *code, int nbyte);
void get_inst_and_disasm(bool can_stdout){
	inst = top->inst;
	char *p = disasm_buf;
	p += sprintf(disasm_buf, "0x%08x: 0x%08x  ", top->PC, inst);
	disassemble(p, disasm_buf + sizeof(disasm_buf) - p, top->PC, (uint8_t*)&inst, 4);
	if(can_stdout) printf("%s\n",disasm_buf);
	log_write("%s\n", disasm_buf);
}
