// NOTE: this file name used to be "dut.c" which is the same with the one in host
// and this casused ld error 

#include <isa/isa.h>
#include <common.h>
#include <host/difftest.h>

extern CPU_state cpu;
// NOTE: pc is for pointing out which isnt casused error
// and cpu.pc is the result of eval
bool isa_difftest_checkregs(CPU_state *ref_r, vaddr_t pc) {
    if(cpu.pc==ref_r->pc){
        for(int i = 0; i < MUXDEF(CONFIG_RVE, 16, 32); i++){
            if(cpu.gpr[i] != ref_r->gpr[i]){
                Log(RED "reg[%d] fail NPC: 0x%08x VS REF: 0x%08x\n" RESET, i, cpu.gpr[i], ref_r->gpr[i]);
                goto FALSE;
            }
        }
		{
			if(cpu.csr[IDX_MSTATUS] != ref_r->csr[IDX_MSTATUS]){
				Log(RED "csr[MSTATUS] fail npc: 0x%08x VS ref: 0x%08x\n", cpu.csr[IDX_MSTATUS], ref_r->csr[IDX_MSTATUS]);
				goto FALSE;
			}
			if(cpu.csr[IDX_MEPC] != ref_r->csr[IDX_MEPC]){
				Log(RED "csr[MSEPC] fail npc: 0x%08x VS ref: 0x%08x\n", cpu.csr[IDX_MEPC], ref_r->csr[IDX_MEPC]);
				goto FALSE;
			}
			if(cpu.csr[IDX_MCAUSE] != ref_r->csr[IDX_MCAUSE]){
				Log(RED "csr[MCAUSE] fail npc: 0x%08x VS ref: 0x%08x\n", cpu.csr[IDX_MCAUSE], ref_r->csr[IDX_MCAUSE]);
				goto FALSE;
			}
			if(cpu.csr[IDX_MTVEC] != ref_r->csr[IDX_MTVEC]){
				Log(RED "csr[MTVEC] fail npc: 0x%08x VS ref: 0x%08x\n", cpu.csr[IDX_MTVEC], ref_r->csr[IDX_MTVEC]);
				goto FALSE;
			}
		      }
        return true;
    }
    Log(RED "Next PC fails in difftest NPC pc[0x%08x] REF pc[0x%08x]\n" RESET,cpu.pc, ref_r->pc);
FALSE:
    Log(RED "diff test fails at PC[0x%08x], inst on this addr may wrong plz check\n" RESET, pc);
    return false;
}

//TODO: 
void isa_difftest_attach() {
}
