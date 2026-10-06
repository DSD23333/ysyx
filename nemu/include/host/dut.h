#ifndef __HOST_DUT_H__
#define __HOST_DUT_H__


#include <common.h>

void init_difftest(char *ref_so_file, long img_size, int port);
void difftest_skip_ref();
void difftest_skip_dut(int nr_ref, int nr_dut);
void difftest_step(vaddr_t pc, vaddr_t npc);

#endif
