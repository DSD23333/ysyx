void engine_start(int argc, char *argv[]);
int is_exit_status_bad();

int main(int argc, char *argv[]) {
    engine_start(argc, argv);
    return is_exit_status_bad();
}


