#include <am.h>

Area heap;


// TEST:
void putch(char ch) {
	putchar((int)ch);
}

void halt(int code) {
	printf("am app in navy halting, code is %d\n", code);
	// should reach here
	while (1);
}
