#ifndef TRACE_H
#define TRACE_H

#include <stdint.h>
#include <cpu/decode.h>

#define UNIT_SIZE 128
void init_iringbuf();
void push_in_iringbuf(char *str);
void print_iringbuf();

void init_mringbuf();
void change_mtrace_range(uint32_t st, uint32_t ed);
void push_in_mringbuf(uint32_t pc, uint32_t inst, uint32_t mem_op_addr);
void print_mringbuf();

void init_ftrace(char *filename);
void ftrace(Decode *s, word_t rd);
void print_ftrace();

#endif
