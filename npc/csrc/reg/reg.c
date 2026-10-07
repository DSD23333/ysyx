#include <stdlib.h>
#include <stdio.h>
#include <Vtop.h>

#include <reg/reg.h>
#include <color.h>

extern Vtop* top;
const char *names_table[] = {
    "pc",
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
    RED     ,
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
        printf("%sreg[%3s]: 0x%08x\n" RESET, color_table[i+1], names_table[i+1], top->registers[i]);
    }
}
void pc_display(){
    printf("PC: 0x%08x\n", top->PC);
}

uint32_t get_reg_value(char *reg_name){
    for (int i = 0 ; i < 33; i++){
        if(strcmp(reg_name, names_table[i]) == 0) {
            if(i == 0){
                return top->PC;
            } 
            else {
                return top->registers[i-1];
            }
        }
    }
    printf("reg name error\n");
    return -1;
}
