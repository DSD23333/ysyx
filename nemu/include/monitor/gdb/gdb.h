#ifndef __GDB_H__
#define __GDB_H__

#include <stdint.h>
#include <stdbool.h>
#include <gdbstub.h>

typedef struct {
	bool     en;
	// bp_type_t type;
	uint32_t addr;
	uint32_t old_inst;
} bp_t;

bool set_bp(uint32_t addr);
bp_t* is_bp(uint32_t addr);
void reset_old_inst(bp_t *bp);




typedef struct {
	bool      en;
	bp_type_t type;
	uint32_t  addr;
	size_t    len;
} wp_t ;
bool set_wp(uint32_t addr, size_t len, bp_type_t type);
wp_t* is_wp(uint32_t addr, size_t len, bp_type_t type);

bool check_wp( uint32_t addr, size_t len, bool is_write);




int  init_gdb(char* com);
void gdb_mainloop();


#endif
