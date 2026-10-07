#ifndef ___HOST_H_
#define ___HOST_H_

#include <stdint.h>
#include <stdbool.h>


// NOTE: for esystem call
void Esystem_handle(char Esystem);
int is_bad_trap();
int Esystem_check();

void get_inst_and_PC_this_cc(bool can_stdout);

#endif
