#include <common.h>


void elf_parse(char *filename);
void init_elf(char *filename){

    // get data form elf
    elf_parse(filename);
}

void check_parse_res();
