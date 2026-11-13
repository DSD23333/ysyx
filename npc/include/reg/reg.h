#ifndef __REG_H__
#define __REG_H__

#include <stdint.h>

typedef struct{
	uint32_t mstatus;
	uint32_t mepc   ;
	uint32_t mcause ;
	uint32_t mtvec  ;
} csr_debug_pack_t;

void debug_write_pc(uint32_t data);
void debug_write_reg(uint32_t data, uint32_t idx);
void debug_write_csr(csr_debug_pack_t pack);
#endif
