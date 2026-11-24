#include <common.h>

#include <fs.h>
#include <device.h>
#include <loader.h>

static Context* do_event(Event event, Context* c) { 
	switch (event.event) {
		case EVENT_YIELD:
		{
			break;
		}
		case EVENT_SYSCALL:
		{
			extern void do_syscall(Context *c);
			do_syscall(c);
			break;
		}
		default: panic("Unhandled event ID = %d", event.event);
	}

	return c;
}

void init_irq(void) {
	Log("Initializing interrupt/exception handler...");
	cte_init(do_event);
}
