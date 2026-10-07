#ifndef MEM_H
#define MEM_H

#include <stdint.h>
#include <common.h>

#define PMEM_LEFT  ((paddr_t)CONFIG_MBASE) // 0x8000 0000
#define PMEM_RIGHT ((paddr_t)CONFIG_MBASE + CONFIG_MSIZE - 1) // 0x8000 0000 + 0x8000 000(128MB) -1
#define RESET_VECTOR (PMEM_LEFT + CONFIG_PC_RESET_OFFSET) // 0x8000 0000

long     load_img(char *filename);
uint32_t host_ram_read(uint32_t addr);
void     scan_mem(int num, uint32_t addr);
uint8_t* guest_to_host(uint32_t addr);

#endif
