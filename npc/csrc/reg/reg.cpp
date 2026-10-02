#include <stdlib.h>
#include <stdio.h>
#include <Vtop.h>

#include <reg/reg.h>
#include <color.h>

extern Vtop* top;
static uint32_t array_pool[32] = {0};
const char *names_table[] = {
    "$0",
    "ra",
    "sp",
    "gp",
    "tp",
    "t0",
    "t1",
    "t2",
    "s0",
    "s1",
    "a0",
    "a1",
    "a2",
    "a3",
    "a4",
    "a5",
    "a6",
    "a7",
    "s2",
    "s3",
    "s4",
    "s5",
    "s6",
    "s7",
    "s8",
    "s9",
    "s10",
    "s11",
    "t3",
    "t4",
    "t5",
    "t6",
};
const char *color_table[] = {
    YELLOW  ,
    GREEN   ,
    CYAN    ,
    CYAN    ,
    CYAN    ,
    MAGENTA ,
    MAGENTA ,
    MAGENTA ,
    BLUE    ,
    BLUE    ,
    GREEN   ,
    GREEN   ,
    GREEN   ,
    GREEN   ,
    GREEN   ,
    GREEN   ,
    GREEN   ,
    GREEN   ,
    BLUE    ,
    BLUE    ,
    BLUE    ,
    BLUE    ,
    BLUE    ,
    BLUE    ,
    BLUE    ,
    BLUE    ,
    BLUE    ,
    BLUE    ,
    MAGENTA ,
    MAGENTA ,
    MAGENTA ,
    MAGENTA ,
};
void reg_display(){
    for(int i = 0; i < 32; i++){
        printf("%sreg[%3s]: 0x%08x\n" RESET, color_table[i], names_table[i], top->registers[i]);
    }
}
void pc_display(){
    printf("PC: 0x%08x\n", top->PC);
}
