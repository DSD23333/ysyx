#ifndef TRACE_H
#define TRACE_H

#include <stdint.h>
#include <cpu/decode.h>

#define UNIT_SIZE 128
void init_itrace();
void itrace(paddr_t addr);
void print_itrace();

void init_mtrace();
void set_mtrace(uint32_t st, uint32_t ed);
void mtrace(Decode *s);
void print_mtrace();

void init_ftrace();
void ftrace(Decode *s);
void print_ftrace();

void init_dtrace();
void dtrace(const char *name, char *logbuf);
void print_dtrace();

void init_etrace();
void etrace(Decode *s);
void print_etrace();

void init_dead_loop();
void dead_loop_check(Decode *s);

#endif
