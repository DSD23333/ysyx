#ifndef __ISA_RISCV_H__
#define __ISA_RISCV_H__

#include <common.h>

typedef struct {
	word_t gpr[MUXDEF(CONFIG_RVE, 16, 32)];
	word_t csr[6];
	vaddr_t pc;
} riscv32_CPU_state;


#endif
