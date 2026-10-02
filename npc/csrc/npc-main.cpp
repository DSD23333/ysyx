#include <verilated.h>

void init_monitor(int, char *[]);
void engine_start();
int is_exit_status_bad();

int main(int argc, char *argv[]) {
    Verilated::commandArgs(argc, argv);

    //TODO: mv monitor init in engine
    init_monitor(argc, argv);
    engine_start();
    return is_exit_status_bad();
}


