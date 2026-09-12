#include "Vtop.h"
#include "verilated.h"
#include <Vtop__Dpi.h>
#include <cstdio>
#include <color.h>

extern Vtop* top;
int Esystem_flag = 0;
void Esystem_set(char Esystem){
    switch (Esystem) {
        case 0x01: {
            // TODO ecall
            break;
        }
        case 0x02: {
            Esystem_flag = 2; //ebreak
            break;
        }
        default: Esystem_flag = 0;
    }
}

int Esystem_check(){
    int need_break = 0;

    if(top->rst == 0 && Esystem_flag != 0) {
        need_break = 1;

        printf(YELLOW "====================================\n");
        printf("Esystem_flag = %d,\n" ,Esystem_flag);
        printf("trap happened, break at %08x\n", top->PC);
        printf("====================================\n" RESET);

        if(top->registers[10] != 0){
            printf(RED"HIT BAD TRAP\n" RESET);
        }else {
            printf(GREEN"HIT GOOD TRAP\n" RESET);
        }
    }
    return need_break;
}
