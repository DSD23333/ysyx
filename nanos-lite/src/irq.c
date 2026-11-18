#include <common.h>

#include <fs.h>
#include <device.h>
#include <loader.h>
#include "syscall.h"

static Context* do_event(Event event, Context* c) { 
	switch (event.event) {
		case EVENT_YIELD:
		{
			break;
		}
		case EVENT_SYSCALL:
		{
			if(c->GPR1 == SYS_execve){
				const char *fname = (char *)c->GPR2;
				// char * const argv = (char *)c->GPR3; // ignore yet
				// char * const envp = (char *)c->GPR4; // ignore yet
				naive_uload(NULL, fname);
				halt(0);
				break;
			}
			if(c->GPR1 == SYS_exit){
				halt(0);
				break;
			}


			if(c->GPR1 == SYS_yield){
				yield();
				c->GPRx = 0;
				break;
			}



			if(c->GPR1 == SYS_brk){
				*(uintptr_t *)(c->GPR2) += c->GPR3;  // brk add
				c->GPRx = 0;
				break;
			}
			if(c->GPR1 == SYS_gettimeofday){
				// FIXME: so not add new reg in AM
				AM_TIMER_UNIX_T unix_us = io_read(AM_TIMER_UNIX);
				long *struct_member = (long*)(c->GPR2);
				struct_member[0] = unix_us.tv_sec;
				struct_member[1] = unix_us.tv_usec;
				c->GPRx = 0;
				break;
			}



			if(c->GPR1 == SYS_open){
				c->GPRx = fs_open((char *)c->GPR2, c->GPR3, c->GPR4);
				break;
			}
			if(c->GPR1 == SYS_write){
				c->GPRx = fs_write(c->GPR2, (void *)c->GPR3, c->GPR4);
				break;
			}
			if(c->GPR1 == SYS_read){
				c->GPRx = fs_read(c->GPR2, (void *)c->GPR3, c->GPR4);
				break;
			}
			if(c->GPR1 == SYS_lseek){
				c->GPRx = fs_lseek(c->GPR2, c->GPR3, c->GPR4);
				break;
			}
			if(c->GPR1 == SYS_close){
				fs_close(c->GPR2);
				c->GPRx = 0;
				break;
			}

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
