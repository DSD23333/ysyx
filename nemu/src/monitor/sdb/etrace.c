#include <common.h>
#include <cpu/decode.h>

#define UNIT_NUM 16
#define UNIT_SIZE 64

static char *eringbuf = NULL;
static char *cur_head = NULL;
static char *buf_end = NULL;

void init_etrace(){
    eringbuf = calloc(UNIT_NUM * UNIT_SIZE, sizeof(char));
    cur_head = eringbuf;
    buf_end  = eringbuf + (UNIT_NUM - 1) * UNIT_SIZE;
}

void etrace(Decode *s){
#if defined CONFIG_ETRACE
	if(s->isa.inst == 0x73){
		snprintf(cur_head, UNIT_SIZE, "%s", s->logbuf);

		if(cur_head == buf_end){
			cur_head = eringbuf; // set to start
		}
		else {
			cur_head += UNIT_SIZE;
		}
	}
#endif
}

void print_etrace(){
#ifndef CONFIG_ETRACE
    printf("this opt is closed in nemuconfig\n");
    return;
#endif
    // this will not happen
    if(eringbuf == NULL){Assert(0, "eringbuf no init!\n");}


    char *print_start_ptr = NULL;
    if(*(cur_head+1) == 0){ // in early stage
        print_start_ptr = eringbuf;
        while (print_start_ptr != cur_head) {
            printf("%s\n", print_start_ptr);
            print_start_ptr += UNIT_SIZE;
        }

    }else { // when covering happen
        print_start_ptr = cur_head;
        do{
            printf("%s\n", print_start_ptr);

            if(print_start_ptr == buf_end){
                print_start_ptr = eringbuf;
            }
            else {
                print_start_ptr += UNIT_SIZE;
            }
        } while(print_start_ptr != cur_head);
    }
}
