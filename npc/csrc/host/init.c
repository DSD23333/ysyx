#include <cpu/cpu.h>

void sdb_mainloop();

void engine_start() {
    //TODO: add code to run sim without any side SDB just raw environment
    sdb_mainloop();
}
