#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <common.h>
#include <memory/paddr.h>

struct unit{
    uint32_t PC;
    uint32_t inst;
    uint32_t mem_op_addr;
};

typedef struct unit unit ;

#define UNIT_NUM 16
#define UNIT_SIZE sizeof(unit)

static unit *dringbuf = NULL;
static unit *cur_head = NULL;
static unit *buf_end = NULL;

void init_dtrace(){
    dringbuf = calloc(UNIT_NUM, UNIT_SIZE);
    cur_head = dringbuf;
    buf_end  = dringbuf + (UNIT_NUM - 1);
}

void push_in_dringbuf(uint32_t PC, uint32_t inst, uint32_t mem_op_addr){
    cur_head->PC          = PC;
    cur_head->inst        = inst;
    cur_head->mem_op_addr = mem_op_addr;

    if(cur_head == buf_end){
        cur_head = dringbuf; // set to start
    }
    else {
        cur_head += 1;
    }
}

void print_dtrace(){
#ifndef CONFIG_DRINGBUF
    printf("dtrace opt is closed in menuconfig\n");
    return;
#endif

    // this will not happen
    if(dringbuf == NULL){printf("dringbuf no init!\n");}

    unit *print_start_ptr = NULL;
    if(cur_head->PC == 0){ // in early stage
        print_start_ptr = dringbuf;
        while (print_start_ptr != cur_head) {
            printf("PC 0x%08x  inst 0x%08x  addr  0x08%x\n", print_start_ptr->PC, print_start_ptr->inst, print_start_ptr->mem_op_addr);
            print_start_ptr += 1;
        }

    }else { // when covering happen
        print_start_ptr = cur_head;
        do{
            printf("PC 0x%08x  inst 0x%08x  addr  0x08%x\n", print_start_ptr->PC, print_start_ptr->inst, print_start_ptr->mem_op_addr);

            if(print_start_ptr == buf_end){
                print_start_ptr = dringbuf;
            }
            else {
                print_start_ptr += 1;
            }
        } while(print_start_ptr != cur_head);
    }
}
