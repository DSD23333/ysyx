#ifndef __cpu_cpu_h__
#define __cpu_cpu_h__

#include <stdint.h>

void cpu_exec(uint64_t n);
void signal_spread_force();

void sim_init();
void sim_exit();

#endif

