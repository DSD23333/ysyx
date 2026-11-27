#include <am.h>
#include <proc.h>
#include <loader.h>

// this is test program for the code below
void hello_fun(void *arg) {
	int j = 1;
	while (1) {
		Log("Hello World from Nanos-lite with arg '%p' for the %dth time!", (uintptr_t)arg, j);
		j ++;
		yield();
	}
}

#define MAX_NR_PROC 4

static PCB pcb[MAX_NR_PROC] __attribute__((used)) = {};
static PCB pcb_boot = {};
PCB *current = NULL;


void switch_boot_pcb() {
	current = &pcb_boot;
}

void context_kload(PCB *pcb, void (*func)(void *), void *arg){
	pcb->cp = kcontext((Area) { pcb->stack, pcb->stack + STACK_SIZE }, func, arg);
}

void context_uload(PCB *pcb, char* filepath){
	uintptr_t entry = loader(pcb, filepath);
	// FIXME: deal with the NULL
	pcb->cp = ucontext(NULL, (Area){NULL, heap.end}, (void*)entry);
}

void init_proc() {
	context_kload(&pcb[0], hello_fun, (void*)0xdeadbeef);
	context_uload(&pcb[1], "/bin/pal");
	switch_boot_pcb();
	// later in main func, we call yield() to start OS-schedule
}

Context* schedule(Context *prev) {
	current->cp = prev;
	// FIXME: if pcb[1] is NULL
	current = (current == &pcb[0] ? &pcb[1] : &pcb[0]);
	return current->cp;
}
