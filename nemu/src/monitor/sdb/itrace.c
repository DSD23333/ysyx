#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <generated/autoconf.h>

#define UNIT_NUM 16
#define UNIT_SIZE 128

static char *iringbuf = NULL;
static char *cur_head = NULL;
static char *buf_end = NULL;

void init_itrace(){
    iringbuf = calloc(UNIT_NUM * UNIT_SIZE, sizeof(char));
    cur_head = iringbuf;
    buf_end  = iringbuf + (UNIT_NUM - 1) * UNIT_SIZE;
}

void push_in_iringbuf(char *str){
#ifndef CONFIG_IRINGBUF
    return;
#endif
    //NOTE: we may need to memset the UNIT to 0 before write in NEW inst-log
    // memset(cur_head, 0, UNIT_SIZE);
    // no we dont need

    snprintf(cur_head, UNIT_SIZE, "%s", str);

    if(cur_head == buf_end){
        cur_head = iringbuf; // set to start
    }
    else {
        cur_head += UNIT_SIZE;
    }
}

void print_itrace(){
#ifndef CONFIG_IRINGBUF
    printf("this opt is closed in nemuconfig\n");
    return;
#endif
    // this will not happen
    if(iringbuf == NULL){printf("iringbuf no init!\n");}

    char *print_start_ptr = NULL;
    if(*(cur_head+1) == 0){ // in early stage
        print_start_ptr = iringbuf;
        while (print_start_ptr != cur_head) {
            printf("%s\n", print_start_ptr);
            print_start_ptr += UNIT_SIZE;
        }

    }else { // when covering happen
        print_start_ptr = cur_head;
        do{
            printf("%s\n", print_start_ptr);

            if(print_start_ptr == buf_end){
                print_start_ptr = iringbuf;
            }
            else {
                print_start_ptr += UNIT_SIZE;
            }
        } while(print_start_ptr != cur_head);
    }
}
