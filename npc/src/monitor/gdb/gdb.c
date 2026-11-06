#include <common.h>
#include <monitor/gdb/gdb.h>
#include <host/npc-state.h>

extern gdbstub_t gdbstub;


// TODO: bp(ebreak pool)

void gdb_mainloop(){
    if (!gdbstub_run(&gdbstub, NULL)) {
        Log("Fail to run in debug mode.\n");
    }
    gdbstub_close(&gdbstub);
	return;
};
