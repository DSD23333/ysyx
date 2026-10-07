#include <host/npc-state.h>
#include <monitor/sdb/sdb.h>

void engine_start() {
    sdb_mainloop();
}

int is_exit_status_bad() {
  int good = (npc_state.state == NPC_END && npc_state.halt_ret == 0) ||
    (npc_state.state == NPC_QUIT);
  return !good;
}
