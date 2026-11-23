#ifndef __NEMU_STATE_H__
#define __NEMU_STATE_H__

#include <common.h>
#include <monitor/gdb/gdb.h>

enum { NEMU_RUNNING, NEMU_STOP, NEMU_END, NEMU_ABORT, NEMU_QUIT };
typedef struct {
  int state;
  vaddr_t halt_pc;
  uint32_t halt_ret;
} NEMUState;
extern NEMUState nemu_state;

void set_nemu_state(int state, vaddr_t pc, int halt_ret);
void invalid_inst(vaddr_t thispc);

#define NEMUTRAP(thispc, code){ \
	extern bp_t* last_bp;\
	last_bp = is_bp(thispc); \
	if(last_bp != NULL){ \
		set_nemu_state(NEMU_STOP, thispc, code); \
	} else{ \
		set_nemu_state(NEMU_END, thispc, code); \
	} \
}
#define NEMUABORT(thispc, code) set_nemu_state(NEMU_ABORT, thispc, code)
#define INV(thispc) invalid_inst(thispc)


#endif
