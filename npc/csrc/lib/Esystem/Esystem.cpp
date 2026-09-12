#include "Vtop.h"
#include "verilated.h"
#include <Vtop__Dpi.h>
#include <cstdio>
#include <color.h>

extern Vtop* top;
int Esystem_flag = 0;
int ret = 0;
void Esystem_handle(char Esystem){
    switch (Esystem) {
        case 0x01: {
            Esystem_flag = 1; // ecall
            printf(YELLOW "====================================\n" );
            printf("Esystem_flag = %d, ecall trigers\n" RESET, Esystem_flag);
            break;
        }
        case 0x02: {
            Esystem_flag = 2; //ebreak
            printf(YELLOW "====================================\n");
            printf("Esystem_flag = %d, ebreak trigers\n" RESET, Esystem_flag);
            if(top->registers[10] != 0){
                ret = 1;
            }
            break;
        }
        default: Esystem_flag = 0;
    }
}
