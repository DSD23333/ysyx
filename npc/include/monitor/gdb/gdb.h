#ifndef __GDB_H__
#define __GDB_H__

#include <stdint.h>
#include <gdbstub.h>

typedef struct {
	bool     en;
	uint32_t addr;
	uint32_t old_inst;
} bp_t;

bool set_soft_bp(uint32_t addr);
bp_t* is_bp(uint32_t addr);
void reset_old_inst(bp_t *bp);
void refresh_bp_slot();


int  init_gdb(char* com);
void gdb_mainloop();


#endif
