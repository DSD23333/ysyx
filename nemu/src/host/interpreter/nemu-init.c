#include <monitor/sdb/sdb.h>
#include <monitor/gdb/gdb.h>
#include <host/nemu-state.h>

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
	int good = (nemu_state.state == NEMU_END && nemu_state.halt_ret == 0) ||
		(nemu_state.state == NEMU_QUIT);
	return !good;
}

