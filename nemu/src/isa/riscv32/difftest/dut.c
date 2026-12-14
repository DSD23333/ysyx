#include <isa.h>
#include <host/difftest.h>
#include "../local-include/reg.h"

extern CPU_state cpu;
bool isa_difftest_checkregs(CPU_state *ref_r, vaddr_t pc) {
    if(cpu.pc==ref_r->pc){
        for(int i = 0; i < 32; i++){
            if(cpu.gpr[i] != ref_r->gpr[i]){
                printf("reg[%d] fail nemu: 0x%08x VS ref: 0x%08x\n", i, cpu.gpr[i], ref_r->gpr[i]);
                goto FALSE;
            }
        }
        return true;
    }
    printf("Next PC fails in difftest nemu pc[0x%08x] ref pc[0x%08x]\n",cpu.pc, ref_r->pc);
FALSE:
    printf("diff test fails at PC[0x%08x] plz check\n", pc);
    return false;
}

//TODO: 
void isa_difftest_attach() {
}
