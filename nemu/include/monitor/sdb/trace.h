#ifndef TRACE_H
#define TRACE_H

#include <stdint.h>

void init_iringbuf();
void push_in_iringbuf(char *str);
void print_iringbuf();

void init_mringbuf();
void change_mtrace_range(uint32_t st, uint32_t ed);
void push_in_mringbuf(char *str);
void print_mringbuf();

#endif
