#include <common.h>

#define SYS_yield 1
// TODO: why do we need
static Context* do_event(Event e, Context* c) {
	switch (e.event) {
		case EVENT_NULL:{ // FIXME:
			halt(0);
			break;
		}
		case EVENT_YIELD:{ // FIXME:
			break;
		}
		case EVENT_SYSCALL:{
			yield();
			c->GPRx = 0;
			break;
		}
		default: panic("Unhandled event ID = %d", e.event);
	}
	return c;
}

void init_irq(void) {
	Log("Initializing interrupt/exception handler...");
	cte_init(do_event);
}
