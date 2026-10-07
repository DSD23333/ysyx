#include <isa.h>
#include <cpu/cpu.h>
#include <host/difftest.h>
#include <memory/paddr.h>

__EXPORT void difftest_memcpy(paddr_t addr, void *buf, size_t n, bool direction) {
	if(direction == DIFFTEST_TO_REF){
		uint8_t *nemu_ram_addr = guest_to_host(addr);
		memcpy(nemu_ram_addr, buf, n);
	}
	else {
		Assert(0, "difftest_memcpy direction error");
	}
}

__EXPORT void difftest_regcpy(void *dut, bool direction) {
	if(direction == DIFFTEST_TO_DUT){
		memcpy(dut, &cpu, sizeof(cpu));
	}
	else {
		Assert(0, "difftest_regcpy direction error");
	}
}

__EXPORT void difftest_exec(uint64_t n) {
	void cpu_exec(uint64_t n);
}

//TODO:
__EXPORT void difftest_raise_intr(word_t NO) {
	assert(0);
}

//NOTE: port may not useful in nemu-ref
__EXPORT void difftest_init(int port) {
	void init_mem();
	init_mem();
	init_isa();
}
