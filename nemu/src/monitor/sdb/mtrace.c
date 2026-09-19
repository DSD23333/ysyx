#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <generated/autoconf.h>
#include <common.h>
#include <memory/paddr.h>

#define UNIT_NUM 16
#define UNIT_SIZE 128

static char *mringbuf = NULL;
static char *cur_head = NULL;
static char *buf_end = NULL;

paddr_t mtrace_addr_st = PMEM_LEFT;
paddr_t mtrace_addr_ed = PMEM_RIGHT;

void init_mtrace(){
    mringbuf = calloc(UNIT_NUM * UNIT_SIZE, sizeof(char));
    cur_head = mringbuf;
    buf_end  = mringbuf + (UNIT_NUM - 1) * UNIT_SIZE;
}

void set_mtrace(uint32_t st, uint32_t ed){
    mtrace_addr_st = st;
    mtrace_addr_ed = ed;
}

void mtrace(char *str){
#ifndef CONFIG_MRINGBUF
    return;
#endif
    snprintf(cur_head, UNIT_SIZE, "%s", str);

    if(cur_head == buf_end){
        cur_head = mringbuf; // set to start
    }
    else {
        cur_head += UNIT_SIZE;
    }
}

void print_mtrace(){
#ifndef CONFIG_MRINGBUF
    printf("this opt is closed in nemuconfig\n");
    return;
#endif
    // this will not happen
    if(mringbuf == NULL){printf("mringbuf no init!\n");}

    printf("0x%08x 0x%08x\n",mtrace_addr_st, mtrace_addr_ed);

    char *print_start_ptr = NULL;
    if(*(cur_head+1) == 0){ // in early stage
        print_start_ptr = mringbuf;
        while (print_start_ptr != cur_head) {
            printf("%s\n", print_start_ptr);
            print_start_ptr += UNIT_SIZE;
        }

    }else { // when covering happen
        print_start_ptr = cur_head;
        do{
            printf("%s\n", print_start_ptr);

            if(print_start_ptr == buf_end){
                print_start_ptr = mringbuf;
            }
            else {
                print_start_ptr += UNIT_SIZE;
            }
        } while(print_start_ptr != cur_head);
    }
}
