#ifndef __TRACE_H__
#define __TRACE_H__

#include <stdint.h>

void init_itrace();
void itrace();
void print_itrace();

void init_mtrace();
void set_mtrace(uint32_t st, uint32_t ed);
void mtrace();
void print_mtrace();

void init_ftrace();
void ftrace();
void print_ftrace();

#endif
