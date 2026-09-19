#ifndef TRACE_H
#define TRACE_H

#include <stdint.h>
#include <cpu/decode.h>

#define UNIT_SIZE 128
void init_itrace();
void push_in_iringbuf(char *str);
void print_itrace();

void init_mtrace();
void change_mtrace_range(uint32_t st, uint32_t ed);
void push_in_mringbuf(uint32_t pc, uint32_t inst, uint32_t mem_op_addr);
void print_mtrace();

void init_ftrace();
void ftrace(Decode *s, word_t rd);
void print_ftrace();

//TODO: dtrace
void init_dtrace();
void dtrace();
void print_dtrace();


#endif
