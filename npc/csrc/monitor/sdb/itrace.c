#include <common.h>

static char *iringbuf = NULL;
static char *cur_head = NULL;
static char *buf_end  =  NULL;

extern char disasm_buf[64];

void init_itrace(){
    iringbuf = (char *)calloc(CONFIG_IRINGBUF_SIZE * CONFIG_INST_BUF_SIZE, sizeof(char));
    cur_head = iringbuf;
    buf_end  = iringbuf + (CONFIG_IRINGBUF_SIZE - 1) * CONFIG_INST_BUF_SIZE;
	Log("ITRACE init done");
}

void itrace(){
	IFNDEF(CONFIG_ITRACE, return);

	   snprintf(cur_head, CONFIG_INST_BUF_SIZE, "%s", disasm_buf);
	   if(cur_head == buf_end){
	       cur_head = iringbuf; // set to start
	   }
	   else {
	       cur_head += CONFIG_INST_BUF_SIZE;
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
            print_start_ptr += CONFIG_INST_BUF_SIZE;
        }

    }else { // when covering happen
        print_start_ptr = cur_head;
        do{
            printf("%s\n", print_start_ptr);

            if(print_start_ptr == buf_end){
                print_start_ptr = iringbuf;
            }
            else {
                print_start_ptr += CONFIG_INST_BUF_SIZE;
            }
        } while(print_start_ptr != cur_head);
    }
}
