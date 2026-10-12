#ifndef __ISA_RISCV_H__
#define __ISA_RISCV_H__

#include <common.h>

// NOTE: since in PA we only use these 4 CSR, and we can use 0 1 2 5 as idx
// 0x300 mstatus
// 1100000000
// 0x341 mepc
// 1101000001
// 0x342 mcause
// 1101000010
// 0x305 mtvec
// 1100000101
#define IDX_MSTATUS 0
#define IDX_MEPC    1
#define IDX_MCAUSE  2
#define IDX_MTVEC   5

// CPU state (PC gpr csr)
typedef struct {
  word_t gpr[MUXDEF(CONFIG_RVE, 16, 32)];
  IFDEF(CONFIG_ISA_riscv, word_t csr[6]);
  vaddr_t pc;
} MUXDEF(CONFIG_RV64, riscv64_CPU_state, riscv32_CPU_state);

// Decode info
typedef struct {
  uint32_t inst;
} MUXDEF(CONFIG_RV64, riscv64_ISADecodeInfo, riscv32_ISADecodeInfo);

// mmu check
#define isa_mmu_check(vaddr, len, type) (MMU_DIRECT)

#endif
