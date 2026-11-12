#ifndef __REG_H__
#define __REG_H__

#include <stdint.h>

void debug_write_pc(uint32_t data);
void debug_write_reg(uint32_t data, uint32_t idx);

#endif
