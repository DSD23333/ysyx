/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include <isa.h>
#include <host/difftest.h>
#include "../local-include/reg.h"

extern CPU_state cpu;
bool isa_difftest_checkregs(CPU_state *ref_r, vaddr_t pc) {
    //NOTE: cpu.pc is the new one which is the dnpc of the old one
    if(cpu.pc==ref_r->pc){
        for(int i = 0; i < 32; i++){
            if(cpu.gpr[i] != ref_r->gpr[i]){
                printf("reg[%d] fail nemu: 0x%08x VS ref: 0x%08x\n", i, cpu.gpr[i], ref_r->gpr[i]);
                goto FALSE;
            }
        }
		// {
		// 	if(cpu.csr[IDX_MSTATUS] != ref_r->csr[IDX_MSTATUS]){
		// 		printf("csr[MSTATUS] fail nemu: 0x%08x VS ref: 0x%08x\n", cpu.csr[IDX_MSTATUS], ref_r->csr[IDX_MSTATUS]);
		// 		goto FALSE;
		// 	}
		// 	if(cpu.csr[IDX_MEPC] != ref_r->csr[IDX_MEPC]){
		// 		printf("csr[MSEPC] fail nemu: 0x%08x VS ref: 0x%08x\n", cpu.csr[IDX_MEPC], ref_r->csr[IDX_MEPC]);
		// 		goto FALSE;
		// 	}
		// 	if(cpu.csr[IDX_MCAUSE] != ref_r->csr[IDX_MCAUSE]){
		// 		printf("csr[MCAUSE] fail nemu: 0x%08x VS ref: 0x%08x\n", cpu.csr[IDX_MCAUSE], ref_r->csr[IDX_MCAUSE]);
		// 		goto FALSE;
		// 	}
		// 	if(cpu.csr[IDX_MTVEC] != ref_r->csr[IDX_MTVEC]){
		// 		printf("csr[MTVEC] fail nemu: 0x%08x VS ref: 0x%08x\n", cpu.csr[IDX_MTVEC], ref_r->csr[IDX_MTVEC]);
		// 		goto FALSE;
		// 	}
		//       }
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
