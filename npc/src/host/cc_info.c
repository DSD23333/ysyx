#include "Vtop.h"
#include <common.h>
#include <npc-utils/disasm.h>
extern Vtop *top;

// NOTE: info of current cycle
uint32_t inst = 0;
uint32_t PC   = 0;
char     disasm_buf[CONFIG_INSTBUF_SIZE] = {0};

void get_inst_and_PC_this_cc(bool can_stdout){
	inst = top->inst;
	PC   = top->PC;
	char *p = disasm_buf;
	p += sprintf(disasm_buf, "0x%08x: 0x%08x  ", PC, inst);
	disassemble(p, disasm_buf + sizeof(disasm_buf) - p, PC, (uint8_t*)&inst, 4);
	if(can_stdout) printf("%s\n",disasm_buf);
	log_write("%s\n", disasm_buf);
}

typedef struct {
  word_t gpr[MUXDEF(CONFIG_RVE, 16, 32)];
  vaddr_t pc;
} MUXDEF(CONFIG_RV64, riscv64_CPU_state, riscv32_CPU_state);
