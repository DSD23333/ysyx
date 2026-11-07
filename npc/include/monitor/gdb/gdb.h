#ifndef __GDB_H__
#define __GDB_H__

#include <stdint.h>
#include <gdbstub.h>

typedef struct {
	bool     en;
	// bp_type_t type;
	uint32_t addr;
	uint32_t old_inst;
} bp_t;

bool set_soft_bp(uint32_t addr);
bp_t* is_bp(uint32_t addr);
void reset_old_inst(bp_t *bp);
void refresh_bp_slot();




typedef struct {
	bool      en;
	bp_type_t type;
	uint32_t  addr;
	size_t    len;

	bool      last_hit;
} wp_t ;
bool set_wp(uint32_t addr, size_t len, bp_type_t type);
bool check_wp( uint32_t addr, size_t len, bool is_write);
wp_t *find_wp();
void del_wp(uint32_t addr);




int  init_gdb(char* com);
void gdb_mainloop();


#endif
