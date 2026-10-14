#include <common.h>
#include <cpu/decode.h>
#include <nemu-utils/read_trace.h>

#define UNIT_NUM 16
static paddr_t array[UNIT_NUM] = {0};
static int head = 0;

void init_itrace(){

}

void itrace(Decode *s){

#ifndef CONFIG_ITRACE
    return;
#endif
	array[head] = s->pc;
	head = (head + 1) % UNIT_NUM;
}

void print_itrace(){
#ifndef CONFIG_ITRACE
    printf("this opt is closed in nemuconfig\n");
    return;
#endif
	if(array[0] == 0) {printf("no inst\n"); return;}

	int print_head;
	if(array[UNIT_NUM - 1] == 0){ // in early stage , no covering
		print_head = 0;
		while (print_head != head) {
			print_extern_disasm_line(array[print_head]);
			print_head ++;
		}
	}
	else {
		print_head = head;
		int st = print_head;
		do {
			print_extern_disasm_line(array[print_head]);
			print_head = (print_head + 1) % UNIT_NUM;
		} while (print_head != st);
	}
}
