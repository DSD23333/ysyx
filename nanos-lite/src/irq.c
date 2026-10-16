#include <common.h>
#include <utils.h>

const char *AM_yeild  = "AM_yeild";
const char *sys_tab[] = {
  "SYS_exit",
  "SYS_yield",
  "SYS_open",
  "SYS_read",
  "SYS_write",
  "SYS_kill",
  "SYS_getpid",
  "SYS_close",
  "SYS_lseek",
  "SYS_brk",
  "SYS_fstat",
  "SYS_time",
  "SYS_signal",
  "SYS_execve",
  "SYS_fork",
  "SYS_link",
  "SYS_unlink",
  "SYS_wait",
  "SYS_times",
  "SYS_gettimeofday"
};
#define SYS_yield 1

// TODO: why do we need e not noly c?
// FIXME: make strace better
static Context* do_event(Event e, Context* c) { 
	// const char *sys_name;
	// if(c->GPR1 == -1) sys_name = AM_yeild;
	// else sys_name = sys_tab[c->GPR1];

	// static int recursion = 0;
	// for(int i = 0; i < recursion; i++) printf("  ");
	// printf("args: 0x%08x 0x%08x 0x%08x, call: [%s]\n",c->GPR2, c->GPR3, c->GPR3, sys_name);

	switch (e.event) {
		case EVENT_NULL: // FIXME:
		{
			halt(0);
			break;
		}
		case EVENT_YIELD: // FIXME:
		{
			break;
		}
		case EVENT_SYSCALL:
		{
			// recursion ++;
			yield();
			c->GPRx = 0;
			break;
		}
		case EVENT_IRQ_IODEV:
		{
			// TODO: add more fg support and error case
			if(c->GPR1 == SYS_write){
				if(c->GPR2 == 1 || c->GPR2 == 2){ // fd
					char *str    = (char *)c->GPR3;
					size_t count = c->GPR4;
					for(size_t i = 0; i < count; i ++){
						putch(*(str+i));
					}
				}
			}

			break;
		}
		default: panic("Unhandled event ID = %d", e.event);
	}

	// for(int i = 0; i < recursion; i++) printf("  ");
	// printf("ret: 0x%08x\n",c->GPRx);
	// if (recursion != 0) recursion --;

	return c;
}

void init_irq(void) {
	Log("Initializing interrupt/exception handler...");
	cte_init(do_event);
}
