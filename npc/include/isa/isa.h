#ifndef __ISA_H__
#define __ISA_H__

#include <common.h>
#include <isa-def.h>

typedef concat(__GUEST_ISA__, _CPU_state) CPU_state;
bool isa_difftest_checkregs(CPU_state *ref_r, vaddr_t pc);

#endif
