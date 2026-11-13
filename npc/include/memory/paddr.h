#ifndef PADDR_T_H
#define PADDR_T_H

#include <stdint.h>
#include <common.h>

#define PMEM_LEFT  ((paddr_t)CONFIG_MBASE) // 0x8000 0000
#define PMEM_RIGHT ((paddr_t)CONFIG_MBASE + CONFIG_MSIZE - 1) // 0x8000 0000 + 0x8000 000(128MB) -1
#define RESET_VECTOR (PMEM_LEFT + CONFIG_PC_RESET_OFFSET) // 0x8000 0000

static inline word_t host_read(void *addr, int len) {
	switch (len) {
		case 1: return *(uint8_t  *)addr;
		case 2: return *(uint16_t *)addr;
		case 4: return *(uint32_t *)addr;
		default: MUXDEF(CONFIG_RT_CHECK, assert(0), return 0);
	}
}

static inline void host_write(void *addr, int len, word_t data) {
	switch (len) {
		case 1: *(uint8_t  *)addr = data; return;
		case 2: *(uint16_t *)addr = data; return;
		case 4: *(uint32_t *)addr = data; return;
		IFDEF(CONFIG_RT_CHECK, default: assert(0));
	}
}




long load_img(char *filename);

static inline bool in_pmem(paddr_t addr) {
	return addr - CONFIG_MBASE < CONFIG_MSIZE;
}

uint8_t* guest_to_host(uint32_t addr);
paddr_t  host_to_guest(uint8_t *haddr);

uint32_t __inst_read(uint32_t Addr);

word_t paddr_read(paddr_t addr, int len);
void   paddr_write(paddr_t addr, int len, word_t data);

void debug_mem_read(size_t addr, size_t len, void* val);
void debug_mem_write(size_t addr, size_t len, void* val);

#endif
