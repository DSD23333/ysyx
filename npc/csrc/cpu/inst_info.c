#include "Vtop.h"
#include <common.h>
extern Vtop *top;

char inst_buf[64] = {0};

void disassemble(char *str, int size, uint64_t pc, uint8_t *code, int nbyte);
void get_disasm(){
	char *p = inst_buf;
	uint32_t inst = top->inst;
    p += snprintf(p, 9, "%08x", inst);
	printf("%s\n",inst_buf);
}
