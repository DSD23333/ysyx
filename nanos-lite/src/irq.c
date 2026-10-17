#include <common.h>
#include <utils.h>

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

static Context* do_event(Event e, Context* c) { 
	switch (e.event) {
		case EVENT_YIELD:
		{
			break;
		}
		case EVENT_SYSCALL:
		{
			printf(RED "SYSCALL arg[0x%08x 0x%08x 0x%08x] TYPE[%s]\n" RESET, c->GPR2, c->GPR3, c->GPR4, sys_tab[c->GPR1]);
			if(c->GPR1 == SYS_exit){
				halt(0);
			}
			if(c->GPR1 == SYS_brk){
				*(uintptr_t *)(c->GPR2) += c->GPR3;  // brk add
				c->GPRx = 0;
			}
			if(c->GPR1 == SYS_yield){
				yield();
				c->GPRx = 0;
			}
			if(c->GPR1 == SYS_write){
				if(c->GPR2 == 1 || c->GPR2 == 2){ // fd
					char *str    = (char *)c->GPR3;
					size_t count = c->GPR4;
					for(size_t i = 0; i < count; i ++){
						putch(*(str+i));
					}
					c->GPRx = 0;
				}
			}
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
