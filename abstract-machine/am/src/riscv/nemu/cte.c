#include <am.h>
#include <riscv/riscv.h>
#include <klib.h>

// NOTE: this is the OS handler which recv the Context and trap Event
static Context* (*user_handler)(Event, Context*) = NULL;

//TODO: what is "irp" means?
Context* __am_irq_handle(Context *c) {
	if (user_handler) {
		// software deals with ecall epc
		if(c->mcause == -1) c->mepc += 4;

		Event ev = {0};
		switch (c->mcause) {
			case -1: ev.event = EVENT_YIELD; break;
			default: ev.event = EVENT_ERROR; break;
		}
		
		c = user_handler(ev, c);
		assert(c != NULL);
	}

	// in init stage we just return the c
	return c;
}

extern void __am_asm_trap(void);

bool cte_init(Context*(*handler)(Event, Context*)) {
	// initialize exception entry
	// NOTE: csrw write the __am_asm_trap func "addr" to trap vec
	// "r" means tell the compiler to write the addr to a gpr then pass to this asm
	asm volatile("csrw mtvec, %0" : : "r"(__am_asm_trap));

	// register event handler
	user_handler = handler;

	return true;
}

Context *kcontext(Area kstack, void (*entry)(void *), void *arg) {
	return NULL;
}

// FIXME: i use a7 a5 for mcause tmply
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
