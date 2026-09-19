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

#ifndef __MEMORY_PADDR_H__
#define __MEMORY_PADDR_H__

#include <common.h>
#include <cpu/decode.h>

#define PMEM_LEFT  ((paddr_t)CONFIG_MBASE) // 0x8000 0000
#define PMEM_RIGHT ((paddr_t)CONFIG_MBASE + CONFIG_MSIZE - 1) // 0x8000 0000 + 0x8000 000(128MB) -1

// the rst addr and the init mem start point (bios)
#define RESET_VECTOR (PMEM_LEFT + CONFIG_PC_RESET_OFFSET) // 0x8000 0000

// note: the guest is the computer itself physically

/* convert the guest physical address in the guest program to host virtual address in NEMU */
uint8_t* guest_to_host(paddr_t paddr);

/* convert the host virtual address in NEMU to guest physical address in the guest program */
paddr_t host_to_guest(uint8_t *haddr);

static inline bool in_pmem(paddr_t addr) {
  return addr - CONFIG_MBASE < CONFIG_MSIZE;
}

// NOTE: Decode *s is for mtrace to store the buf, sometimes we need to pass NULL
#define IS_INST_MEM_OP 1
#define NOT_INST_MEM_OP 0
word_t paddr_read (paddr_t addr, int len, int is_inst_mem_op);
void   paddr_write(paddr_t addr, int len, word_t data);
#endif






