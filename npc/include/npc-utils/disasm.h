#ifndef __NEMU_UTILS_DISASM_H__
#define __NEMU_UTILS_DISASM_H__
#include <stdint.h>
void init_disasm();
void disassemble(char *str, int size, uint64_t pc, uint8_t *code, int nbyte);
#endif
