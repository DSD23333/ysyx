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
#include <memory/paddr.h>
#include <cpu/decode.h>

// TODO there is still no concept of virtural mem now
word_t vaddr_ifetch(vaddr_t addr, int len) {
  return paddr_read(addr, len, NULL);
}

word_t vaddr_read(vaddr_t addr, int len, Decode *s) {
  return paddr_read(addr, len, s);
}

void vaddr_write(vaddr_t addr, int len, word_t data, Decode *s) {
  paddr_write(addr, len, data, s);
}
