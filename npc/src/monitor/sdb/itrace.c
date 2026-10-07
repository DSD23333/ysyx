#include <common.h>
#include <host/cc_info.h>

static char *iringbuf = NULL;
static char *cur_head = NULL;
static char *buf_end  = NULL;

extern info cc_info;

void init_itrace(){
#ifdef CONFIG_ITRACE
    iringbuf = (char *)calloc(CONFIG_IRING_SIZE * CONFIG_INSTBUF_SIZE, sizeof(char));
    cur_head = iringbuf;
    buf_end  = iringbuf + (CONFIG_IRING_SIZE - 1) * CONFIG_INSTBUF_SIZE;
	Log("ITRACE init done");
#endif
}

void itrace(){
	IFNDEF(CONFIG_ITRACE, return);

	   snprintf(cur_head, CONFIG_INSTBUF_SIZE, "%s", cc_info.disasm);
	   if(cur_head == buf_end){
	       cur_head = iringbuf; // set to start
	   }
	   else {
	       cur_head += CONFIG_INSTBUF_SIZE;
	   }
}

void print_itrace(){
#ifndef CONFIG_ITRACE
    printf("this opt is closed in nemuconfig\n");
    return;
#endif
    // this will not happen
    if(iringbuf == NULL){printf("iringbuf no init!\n"); return;}

    char *print_start_ptr = NULL;
    if(*(cur_head+1) == 0){ // in early stage
        print_start_ptr = iringbuf;
        while (print_start_ptr != cur_head) {
            printf("%s\n", print_start_ptr);
            print_start_ptr += CONFIG_INSTBUF_SIZE;
        }

    }else { // when covering happen
        print_start_ptr = cur_head;
        do{
            printf("%s\n", print_start_ptr);

            if(print_start_ptr == buf_end){
                print_start_ptr = iringbuf;
            }
            else {
                print_start_ptr += CONFIG_INSTBUF_SIZE;
            }
        } while(print_start_ptr != cur_head);
    }
}
