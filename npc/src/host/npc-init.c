#include <host/npc-state.h>
#include <monitor/sdb/sdb.h>
#include <monitor/gdb/gdb.h>

#include <common.h>

void engine_start() {
	extern bool use_sdb;
	if(use_sdb){
		Log("use sdb");
		sdb_mainloop();
	}
	else {
		Log("use gdb");
		gdb_mainloop();
	}
}

int is_exit_status_bad() {
	int good = (npc_state.state == NPC_END && npc_state.halt_ret == 0) || (npc_state.state == NPC_QUIT);
	return !good;
}
