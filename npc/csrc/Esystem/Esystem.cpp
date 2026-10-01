//FIXME: move this in into engine or monitor or cpu-exec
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


static int bad_trap = 0;
int is_bad_trap(){
    return bad_trap;
}

int Esystem_check(){
    int need_break = 0;

    if(top->rst == 0 && Esystem_flag != 0) {
        need_break = 1;

        printf(YELLOW "====================================\n");
        printf("Esystem_flag = %d,\n" ,Esystem_flag);
        printf("trap happened, break at [0x%08x]\n", top->PC);
        printf("====================================\n" RESET);

        if(top->registers[10] != 0){
            bad_trap = 1;
            printf(RED"HIT BAD TRAP\n" RESET);
        }else {
            printf(GREEN"HIT GOOD TRAP\n" RESET);
        }
    }
    return need_break;
}
