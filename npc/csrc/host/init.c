
void init_monitor(int, char *[]);
void sdb_mainloop();

void engine_start(int argc, char *argv[]) {
    init_monitor(argc, argv);
    sdb_mainloop();
}
