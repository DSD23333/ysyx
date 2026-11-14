#include <dlfcn.h>

#include <common.h>
#include "Vtop.h"
#include <isa/isa.h>

#include <memory/paddr.h>
#include <reg/reg.h>
#include <host/npc-state.h>
#include <host/difftest.h>

typedef void (*my_memcpy)(paddr_t addr, void *buf, size_t n, bool direction);
typedef void (*my_regcpy)(void *dut, bool direction);
typedef void (*my_exec)(uint64_t n);
typedef void (*my_raise_intr)(uint64_t NO);
typedef void (*my_init)(int port);

my_memcpy			 ref_difftest_memcpy			= NULL;
my_regcpy			 ref_difftest_regcpy			= NULL;
my_exec				 ref_difftest_exec				= NULL;
my_raise_intr	     ref_difftest_raise_intr     	= NULL;
my_init				 ref_difftest_init				= NULL;

#ifdef CONFIG_DIFFTEST

static bool is_skip_ref_next_one = false;
static bool is_skip_ref = false;
static int skip_dut_nr_inst = 0;

extern Vtop *top;
void difftest_skip_ref_next_one(){
	is_skip_ref_next_one = 1;
}
void difftest_skip_ref() {
	is_skip_ref = true;
	skip_dut_nr_inst = 0;
}

void difftest_skip_dut(int nr_ref, int nr_dut) {
	skip_dut_nr_inst += nr_dut;
	while (nr_ref -- > 0) {
		ref_difftest_exec(1);
	}
}

void init_difftest(char *ref_so_file, long img_size, int port) {
	assert(ref_so_file != NULL);

	void *handle;
	handle = dlopen(ref_so_file, RTLD_LAZY);
	assert(handle);

	ref_difftest_memcpy		 = (my_memcpy)dlsym(handle, "difftest_memcpy");
	assert(ref_difftest_memcpy);

	ref_difftest_regcpy		 = (my_regcpy)dlsym(handle, "difftest_regcpy");
	assert(ref_difftest_regcpy);

	ref_difftest_exec			 = (my_exec)dlsym(handle, "difftest_exec");
	assert(ref_difftest_exec);

	ref_difftest_raise_intr = (my_raise_intr)dlsym(handle, "difftest_raise_intr");
	assert(ref_difftest_raise_intr);

	ref_difftest_init = (my_init)dlsym(handle, "difftest_init");
	assert(ref_difftest_init);

	Log("Differential testing: %s", GREEN "ON" RESET);
	Log("The result of every instruction will be compared with %s. ", ref_so_file);

	ref_difftest_init(port);
	ref_difftest_memcpy(RESET_VECTOR, guest_to_host(RESET_VECTOR), img_size, DIFFTEST_TO_REF);

	extern CPU_state cpu;
	ref_difftest_regcpy(&cpu, DIFFTEST_TO_REF);
}

static void checkregs(CPU_state *ref, vaddr_t pc) {
	if (!isa_difftest_checkregs(ref, pc)) {
		npc_state.state = NPC_ABORT;
		npc_state.halt_pc = pc;
	}
}

extern CPU_state cpu;
//NOTE: in parent level code, they will pass dut's PC and dut's next pc
// PC is for pointing out which inst cause error and next-pc serves as a part of eval result
void difftest_step(vaddr_t pc, vaddr_t npc) {
	CPU_state ref_r;

	if (skip_dut_nr_inst > 0) {
		ref_difftest_regcpy(&ref_r, DIFFTEST_TO_DUT);
		if (ref_r.pc == npc) {
			skip_dut_nr_inst = 0;
			checkregs(&ref_r, npc);
			return;
		}
		skip_dut_nr_inst --;
		if (skip_dut_nr_inst == 0)
			panic("can not catch up with ref.pc = " FMT_WORD " at pc = " FMT_WORD, ref_r.pc, pc);
		return;
	}

	if(is_skip_ref_next_one){
		static int count = 0;
		count ++;
		if(count == 2){
			ref_difftest_regcpy(&cpu, DIFFTEST_TO_REF);
			is_skip_ref_next_one = 0;
			count = 0;
			return;
		}

	}

	if (is_skip_ref) {
		ref_difftest_regcpy(&cpu, DIFFTEST_TO_REF);
		is_skip_ref = false;
		return;
	}

	ref_difftest_exec(1);
	ref_difftest_regcpy(&ref_r, DIFFTEST_TO_DUT);

	checkregs(&ref_r, pc);
}
#else
void init_difftest(char *ref_so_file, long img_size, int port) { }
#endif
