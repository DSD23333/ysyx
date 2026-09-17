#include <common.h>
#include <stdio.h>

static FILE *fp = NULL;

void elf_parse(FILE *fp){


}

void init_elf(char *filename){
    printf("%s", filename);
    fp = fopen(filename, "rb");
    if(fp == NULL){
        Assert(fp, "Can not open '%s'", filename);
    }

    elf_parse(fp);
    fclose(fp);
}

void check_parse_res();
