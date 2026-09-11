#include <Vtop__Dpi.h>
#include <cstdio>

int Esystem_flag = 0;
void Esystem_handle(char Esystem){
    switch (Esystem) {
        case 0x01: {
                       Esystem_flag = 1; // ecall
                       printf("Esystem_flag = %d, ecall trigers\n", Esystem_flag);
                       break;
                   }
        case 0x02: {
                       Esystem_flag = 2; //ebreak
                       printf("Esystem_flag = %d, ebreak trigers\n", Esystem_flag);
                       break;
                   }
        default: Esystem_flag = 0;
    }
}
