#ifndef MEM_H
#define MEM_H

#include <stdint.h>

long     load_img(char *filename);
uint32_t host_ram_read(uint32_t addr);
void     scan_mem(int num, uint32_t addr);
uint8_t* guest_to_host(uint32_t addr);

#endif
