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

#include <isa.h> // this extern the cpu_state var
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "utils.h"

const char *regs_table_forprint[] = {
    ANSI_FG_GREEN   "pc"  ANSI_NONE,
    ANSI_FG_YELLOW  "$0"  ANSI_NONE,
    ANSI_FG_GREEN   "ra"  ANSI_NONE,
    ANSI_FG_CYAN    "sp"  ANSI_NONE,
    ANSI_FG_CYAN    "gp"  ANSI_NONE,
    ANSI_FG_CYAN    "tp"  ANSI_NONE,
    ANSI_FG_MAGENTA "t0"  ANSI_NONE,
    ANSI_FG_MAGENTA "t1"  ANSI_NONE,
    ANSI_FG_MAGENTA "t2"  ANSI_NONE,
    ANSI_FG_BLUE    "s0"  ANSI_NONE,
    ANSI_FG_BLUE    "s1"  ANSI_NONE,
    ANSI_FG_GREEN   "a0"  ANSI_NONE,
    ANSI_FG_GREEN   "a1"  ANSI_NONE,
    ANSI_FG_GREEN   "a2"  ANSI_NONE,
    ANSI_FG_GREEN   "a3"  ANSI_NONE,
    ANSI_FG_GREEN   "a4"  ANSI_NONE,
    ANSI_FG_GREEN   "a5"  ANSI_NONE,
    ANSI_FG_GREEN   "a6"  ANSI_NONE,
    ANSI_FG_GREEN   "a7"  ANSI_NONE,
    ANSI_FG_BLUE    "s2"  ANSI_NONE,
    ANSI_FG_BLUE    "s3"  ANSI_NONE,
    ANSI_FG_BLUE    "s4"  ANSI_NONE,
    ANSI_FG_BLUE    "s5"  ANSI_NONE,
    ANSI_FG_BLUE    "s6"  ANSI_NONE,
    ANSI_FG_BLUE    "s7"  ANSI_NONE,
    ANSI_FG_BLUE    "s8"  ANSI_NONE,
    ANSI_FG_BLUE    "s9"  ANSI_NONE,
    ANSI_FG_BLUE    "s10" ANSI_NONE,
    ANSI_FG_BLUE    "s11" ANSI_NONE,
    ANSI_FG_MAGENTA "t3"  ANSI_NONE,
    ANSI_FG_MAGENTA "t4"  ANSI_NONE,
    ANSI_FG_MAGENTA "t5"  ANSI_NONE,
    ANSI_FG_MAGENTA "t6"  ANSI_NONE,
};
const char *regs_table[] = {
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

void isa_reg_display() {
    printf("%s = 0x%08x\n",regs_table_forprint[0], cpu.pc);

    // NOTE: count i is the idx of print table not cpu.gpr
    int i;
    for(i = 0+1; i < 32+1; i++){
        printf("reg[%s] = 0x%08x\n",regs_table_forprint[i], cpu.gpr[i-1]); //NOTE: -1
    }
	printf("mstatus: 0x%08x\n", cpu.csr[0]);
	printf("mepc   : 0x%08x\n", cpu.csr[1]);
	printf("mcause : 0x%08x\n", cpu.csr[2]);
	printf("mtvec  : 0x%08x\n", cpu.csr[5]);
    printf("\n");
}

word_t isa_reg_str2val(const char *s) {
    if(s[0]=='p'&&s[1]=='c'){
        return cpu.pc;
    }

	for (int i = 1; i <= 33; i++){
		if(strcmp(s, regs_table[i]) == 0){
	        return cpu.gpr[i-1]; //NOTE: -1
    	}
	}
	printf("reg name error\n");
    return 0;
}




