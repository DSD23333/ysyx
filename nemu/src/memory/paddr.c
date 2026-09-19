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

#include <generated/autoconf.h>

#include <memory/host.h>
#include <memory/paddr.h>
#include <device/mmio.h>
#include <monitor/sdb/trace.h>
#include <isa.h>

#if   defined(CONFIG_PMEM_MALLOC)
static uint8_t *pmem = NULL;
#else // CONFIG_PMEM_GARRAY
static uint8_t pmem[CONFIG_MSIZE] PG_ALIGN = {}; // 4kb page align for a 128MB MSIZE
#endif

// note: these shift happen on 128MB size space
// phy to usr (or for orignal pmem arry)
uint8_t* guest_to_host(paddr_t paddr) { return pmem + paddr - CONFIG_MBASE; }
// usr to phy
paddr_t host_to_guest(uint8_t *haddr) { return haddr - pmem + CONFIG_MBASE; }

static word_t pmem_read(paddr_t addr, int len) {
  word_t ret = host_read(guest_to_host(addr), len);
  return ret;
}

static void pmem_write(paddr_t addr, int len, word_t data) {
  host_write(guest_to_host(addr), len, data);
}

static void out_of_bound(paddr_t addr) {
  panic("address = " FMT_PADDR " is out of bound of pmem [" FMT_PADDR ", " FMT_PADDR "] at pc = " FMT_WORD,
      addr, PMEM_LEFT, PMEM_RIGHT, cpu.pc);
}

// NOTE: lib exposed below
void init_mem() {
#if   defined(CONFIG_PMEM_MALLOC)
  pmem = malloc(CONFIG_MSIZE);
  assert(pmem);
#endif
  // set pmem with rand byte
  IFDEF(CONFIG_MEM_RANDOM, memset(pmem, rand(), CONFIG_MSIZE));
  Log("physical memory area [" FMT_PADDR ", " FMT_PADDR "]", PMEM_LEFT, PMEM_RIGHT);
}

extern paddr_t mtrace_addr_st;
extern paddr_t mtrace_addr_ed;
extern int is_mem_op;
extern int is_device;

word_t paddr_read(paddr_t addr, int len, int is_inst_mem_op) {
#if defined(CONFIG_MRINGBUF)
        if(addr >= mtrace_addr_st && addr <= mtrace_addr_ed && is_inst_mem_op == IS_INST_MEM_OP){
            is_mem_op = 1;
        }
#endif

    if (likely(in_pmem(addr))) return pmem_read(addr, len);

#if defined (CONFIG_DEVICE)
    is_device = 1;
    return mmio_read(addr, len);
#endif

    out_of_bound(addr);
    return 0;
}

void paddr_write(paddr_t addr, int len, word_t data) {
#if defined(CONFIG_MRINGBUF)
        if(addr >= mtrace_addr_st && addr <= mtrace_addr_ed){
            is_mem_op = 1;
        }
#endif

    if (likely(in_pmem(addr))) { pmem_write(addr, len, data); return; }

#if defined (CONFIG_DEVICE)
    is_device = 1;
    mmio_write(addr, len, data);
    return;
#endif

    out_of_bound(addr);
}



