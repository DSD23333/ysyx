#include <am.h>
#include <proc.h>
#include <loader.h>
#include <memory.h>

// kernel thread
void hello_fun(void *arg) {
	int j = 1;
	while (1) {
		Log("Hello World from Nanos-lite with arg '%p' for the %dth time!", (uintptr_t)arg, j);
		j ++;
		yield();
	}
}

#define MAX_NR_PROC 4

// for user and kernel threads
static PCB pcb[MAX_NR_PROC] __attribute__((used)) = {};
// for os itself
static PCB pcb_boot = {};

PCB *current = NULL;

// TODO: use this func to init the pcb_boot?
void switch_boot_pcb() {
	current = &pcb_boot;
}

void context_kload(PCB *pcb, void (*func)(void *), void *arg){
	pcb->cp = kcontext((Area) { pcb->stack, pcb->stack + STACK_SIZE }, func, arg);
}

void context_uload(PCB *pcb, const char *filename, char *const argv[], char *const envp[]){
	uintptr_t entry = loader(pcb, filename);

	uintptr_t stack_base = (uintptr_t)new_page(8);
	uintptr_t stack_end = stack_base + 8 * PGSIZE;
	Log("User stack: [%p, %p)",  (void *)stack_base, (void *)stack_end);

	uintptr_t sp = stack_end;

	int argc = 0;
    int envc = 0;
    while (argv && argv[argc] != NULL) {
        argc++;
    }
    while (envp && envp[envc] != NULL) {
        envc++;
    }
	// +1 for NULL ptr space
	uintptr_t argv_ptr[argc + 1];
    uintptr_t envp_ptr[envc + 1];

	// copy the str
    for (int i = envc - 1; i >= 0; i--) {
        size_t len = strlen(envp[i]) + 1;
        sp -= len;
        memcpy((void *)sp, envp[i], len);
        envp_ptr[i] = sp;
    }

    for (int i = argc - 1; i >= 0; i--) {
        size_t len = strlen(argv[i]) + 1;
        sp -= len;
        memcpy((void *)sp, argv[i], len);
        argv_ptr[i] = sp;
    }

    sp &= ~((uintptr_t)sizeof(uintptr_t) - 1);

    #define PUSH(v) do { \
        sp -= sizeof(uintptr_t); \
        *(uintptr_t *)sp = (uintptr_t)(v); \
    } while (0)

    PUSH(0); // the NULL
    for (int i = envc - 1; i >= 0; i--) {
        PUSH(envp_ptr[i]);
    }

    PUSH(0); // the NNLL
    for (int i = argc - 1; i >= 0; i--) {
        PUSH(argv_ptr[i]);
    }

    PUSH(argc);

    #undef PUSH
	uintptr_t argc_ptr = sp;

	pcb->cp = ucontext(NULL, (Area){ pcb->stack, pcb->stack + STACK_SIZE }, (void*)entry);

	pcb->cp->GPRx   = sp;
	pcb->cp->gpr[5] = argc_ptr; // save to t0
}

// this is important to some test app
char *tmp[] = {
	"pal"
	"--skip",
	NULL
};

void init_proc() {
	context_kload(&pcb[0], hello_fun, (void*)0xdeadbeef);
	context_uload(&pcb[1], "/bin/bmp-test", tmp, NULL);
	switch_boot_pcb();
	// later in main func, we call yield() to start OS-schedule
}

Context* schedule(Context *prev) {
	current->cp = prev;
	current = (current == &pcb[0] ? &pcb[1] : &pcb[0]);
	return current->cp;
}
