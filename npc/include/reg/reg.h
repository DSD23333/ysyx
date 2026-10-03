#ifndef __REG_H__
#define __REG_H__

#include <stdint.h>

void reg_display();
void pc_display();
uint32_t get_reg_value(char *reg_name);

#endif
