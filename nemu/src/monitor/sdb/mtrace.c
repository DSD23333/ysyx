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

static unit *mringbuf = NULL;
static unit *cur_head = NULL;
static unit *buf_end = NULL;

// NOTE: default value
paddr_t mtrace_addr_st = PMEM_LEFT;
paddr_t mtrace_addr_ed = PMEM_RIGHT;

void init_mringbuf(){
#if defined(CONFIG_MRINGBUF)
    mringbuf = calloc(UNIT_NUM, UNIT_SIZE);
    cur_head = mringbuf;
    buf_end  = mringbuf + (UNIT_NUM - 1);
#endif
}

void change_mtrace_range(uint32_t st, uint32_t ed){
    mtrace_addr_st = st;
    mtrace_addr_ed = ed;
}

void push_in_mringbuf(uint32_t PC, uint32_t inst, uint32_t mem_op_addr){
    cur_head->PC          = PC;
    cur_head->inst        = inst;
    cur_head->mem_op_addr = mem_op_addr;

    if(cur_head == buf_end){
        cur_head = mringbuf; // set to start
    }
    else {
        cur_head += 1;
    }
}

void print_mringbuf(){
#ifndef CONFIG_MRINGBUF
    printf("mtrace opt is closed in menuconfig\n");
    return;
#endif

    printf("mtrace range : 0x%08x 0x%08x\n",mtrace_addr_st, mtrace_addr_ed);

    // this will not happen
    if(mringbuf == NULL){printf("mringbuf no init!\n");}

    unit *print_start_ptr = NULL;
    if(cur_head->PC == 0){ // in early stage
        print_start_ptr = mringbuf;
        while (print_start_ptr != cur_head) {
            printf("PC 0x%08x  inst 0x%08x  addr  0x08%x\n", print_start_ptr->PC, print_start_ptr->inst, print_start_ptr->mem_op_addr);
            print_start_ptr += 1;
        }

    }else { // when covering happen
        print_start_ptr = cur_head;
        do{
            printf("PC 0x%08x  inst 0x%08x  addr  0x08%x\n", print_start_ptr->PC, print_start_ptr->inst, print_start_ptr->mem_op_addr);

            if(print_start_ptr == buf_end){
                print_start_ptr = mringbuf;
            }
            else {
                print_start_ptr += 1;
            }
        } while(print_start_ptr != cur_head);
    }
}
