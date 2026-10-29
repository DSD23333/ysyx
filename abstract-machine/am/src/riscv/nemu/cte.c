#include <am.h>
#include <riscv/riscv.h>
#include <klib.h>

enum {
  SYS_exit,
  SYS_yield,
  SYS_open,
  SYS_read,
  SYS_write,
  SYS_kill,
  SYS_getpid,
  SYS_close,
  SYS_lseek,
  SYS_brk,
  SYS_fstat,
  SYS_time,
  SYS_signal,
  SYS_execve,
  SYS_fork,
  SYS_link,
  SYS_unlink,
  SYS_wait,
  SYS_times,
  SYS_gettimeofday
};

static Context* (*user_handler)(Event, Context*) = NULL;

Context* __am_irq_handle(Context *c) {
	if (user_handler) {
		// NOTE: software deals with ecall epc
		if(c->mcause == 0xb) c->mepc += 4;

		Event ev = {0};

		switch (c->GPR1) { // a7 in RV which store the SYS-IDX

			case SYS_open : ev.event = EVENT_SYSCALL; break;
			case SYS_read : ev.event = EVENT_SYSCALL; break;
			case SYS_write: ev.event = EVENT_SYSCALL; break;
			case SYS_lseek: ev.event = EVENT_SYSCALL; break;
			case SYS_close: ev.event = EVENT_SYSCALL; break;

			case SYS_brk          : ev.event = EVENT_SYSCALL; break;
			case SYS_gettimeofday : ev.event = EVENT_SYSCALL; break;

			case SYS_exit   : ev.event = EVENT_SYSCALL; break;
			case SYS_execve : ev.event = EVENT_SYSCALL; break;

			// this still no use
			case SYS_yield: ev.event = EVENT_SYSCALL; break;

			// this is yield()'s res which goto handler
			case -1       : ev.event = EVENT_YIELD;   break;

			default:        ev.event = EVENT_ERROR;   break;
		}
		
		c = user_handler(ev, c);
		assert(c != NULL);
	}

	return c;
}

extern void __am_asm_trap(void);

bool cte_init(Context*(*handler)(Event, Context*)) {
	// initialize exception entry
	asm volatile("csrw mtvec, %0" : : "r"(__am_asm_trap));

	// register event handler
	user_handler = handler;

	return true;
}

// for pack func
typedef struct {
	void *tentry;
	void *parameter;
	void *texit;
} package_arg;

Context *kcontext(Area kstack, void (*entry)(void *), void *arg) {

	// set some where near stack end as Context
	Context *cp = (Context *)(kstack.end - sizeof(Context));

	// just init the very first ret pc(actually the entry)
	cp->mepc = (uintptr_t)entry;

	// set mstatus
	cp->mstatus = 0x1800;

	// a0
	cp->GPR2    = (uintptr_t)arg;

	// NOTE: code below is for rt-thread
	package_arg *pack = (package_arg *)arg;
	// a1
	cp->GPR3    = (uintptr_t)pack->tentry;
	// a2
	cp->GPR4    = (uintptr_t)pack->parameter;
	// a3
	cp->gpr[13] = (uintptr_t)pack->texit;

	return cp;
}

void yield() {
#ifdef __riscv_e
	asm volatile("li a5, -1; ecall");
#else
	asm volatile("li a7, -1; ecall");
#endif
}

bool ienabled() {
  return false;
}

void iset(bool enable) {
}
