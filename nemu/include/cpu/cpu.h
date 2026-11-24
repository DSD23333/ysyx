#ifndef __cpu_cpu_h__
#define __cpu_cpu_h__

#include <common.h>
#include <host/nemu-state.h>

#include <isa.h>
extern CPU_state cpu;
void cpu_exec(uint64_t n);


#endif
