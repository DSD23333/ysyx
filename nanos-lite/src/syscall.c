#include <common.h>
#include <fs.h>
#include <device.h>
#include <loader.h>
#include <proc.h>
#include "syscall.h"

void do_syscall(Context *c) {
	uintptr_t a[4];
	a[0] = c->GPR1;

	switch (a[0]) {
		case SYS_execve: {
			const char *fname = (char *)c->GPR2;
			char ** const argv = (char **)c->GPR3;
			char ** const envp = (char **)c->GPR4;
			extern void context_uload(PCB *pcb, const char *filename, char *const argv[], char *const envp[]);
			context_uload(current, fname, argv, envp);
			yield();
			halt(0);
			break;
		}
		case SYS_exit: {
			halt(0);
			break;
		}
		case SYS_yield: {
			yield();
			c->GPRx = 0;
			break;
		}
		case SYS_brk: {
			*(uintptr_t *)(c->GPR2) += c->GPR3;  // brk add
			c->GPRx = 0;
			break;
		}
		case SYS_gettimeofday: {
			AM_TIMER_UNIX_T unix_us = io_read(AM_TIMER_UNIX);
			long *struct_member = (long *)(c->GPR2);
			struct_member[0] = unix_us.tv_sec;
			struct_member[1] = unix_us.tv_usec;
			c->GPRx = 0;
			break;
		}
		case SYS_open: {
			c->GPRx = fs_open((char *)c->GPR2, c->GPR3, c->GPR4);
			break;
		}
		case SYS_write: {
			c->GPRx = fs_write(c->GPR2, (void *)c->GPR3, c->GPR4);
			break;
		}
		case SYS_read: {
			c->GPRx = fs_read(c->GPR2, (void *)c->GPR3, c->GPR4);
			break;
		}
		case SYS_lseek: {
			c->GPRx = fs_lseek(c->GPR2, c->GPR3, c->GPR4);
			break;
		}
		case SYS_close: {
			fs_close(c->GPR2);
			c->GPRx = 0;
			break;
		}
		default:
			panic("Unhandled syscall ID = %d", a[0]);
	}
}
