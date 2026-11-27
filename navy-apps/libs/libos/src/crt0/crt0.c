#include <stdint.h>
#include <stdlib.h>
#include <assert.h>

int main(int argc, char *argv[], char *envp[]);

extern char **environ;
extern void __libc_init_array(void);

// in up level code we pass the addr of argc to call_main
void call_main(uintptr_t *args) {
	// for cpp
	__libc_init_array();

	// parse the arg form ptr
	int    argc = *(args);
	char **argv = (char **)*(args + 1);
	char **envp = (char **)*(args + 1 + argc + 1);

	environ = envp;
	exit(main(argc, argv, envp));
	assert(0);
}
