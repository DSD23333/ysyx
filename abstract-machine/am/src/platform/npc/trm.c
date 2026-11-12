#include <am.h>
#include <klib-macros.h>
#include <klib.h>

#include <npc.h>

extern char _heap_start;
int main(const char *args);

extern char _pmem_start;
#define PMEM_SIZE (128 * 1024 * 1024)
#define PMEM_END	((uintptr_t)&_pmem_start + PMEM_SIZE)
Area heap = RANGE(&_heap_start, PMEM_END);

static const char mainargs[MAINARGS_MAX_LEN] = TOSTRING(MAINARGS_PLACEHOLDER); // defined in CFLAGS

void putch(char ch) {
	outb(SERIAL_PORT, ch);
}

void halt(int code) {
		asm volatile("mv a0, %0; ebreak" : :"r"(code));
		while (1);
}

void _trm_init() {
	// uint32_t cycle    = 0;
	// uint32_t vendorid = 0;
	// uint32_t archid	  = 0;
	//
	// __asm__ volatile ("csrr %0, mcycle"    : "=r"(cycle));
	// __asm__ volatile ("csrr %0, mvendorid" : "=r"(vendorid));
	// __asm__ volatile ("csrr %0, marchid"   : "=r"(archid));
	//
	// printf("%x\n", cycle);
	// printf("%x\n", vendorid);
	// printf("%d\n", archid);

	int ret = main(mainargs);
	halt(ret);
}



