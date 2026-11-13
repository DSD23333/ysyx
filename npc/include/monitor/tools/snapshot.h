#ifndef __SNAPSHOT_H__
#define __SNAPSHOT_H__

#include <stdint.h>

typedef struct{
	uint32_t arch;

	uint32_t numb_of_reg;

	uint32_t numb_of_csr;

	uint32_t size_of_mem;
} snap_head_t;

void save_snapshot(char *filename);
void load_snapshot(char *filename);

#endif
