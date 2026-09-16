


#include <stdlib.h>
#include <stdio.h>

#define UNIT_NUM 16
#define UNIT_SIZE 128

static char *ringbuf = NULL;
static char *cur_head = NULL;
static char *buf_end = NULL;

void init_iringbuf(){
    ringbuf = calloc(UNIT_NUM * UNIT_SIZE, sizeof(char));
    cur_head = ringbuf;
    buf_end  = ringbuf + (UNIT_NUM - 1) * UNIT_SIZE;
}

void push_in_ring_buf(char *str){
    printf("push\n");
}

void print_ring_buf(){
    printf("implement me !\n");
}
