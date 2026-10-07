#include <common.h>
#include <Vtop__Dpi.h>
#include <host/cc_info.h>

static char *mringbuf = NULL;
static char *cur_head = NULL;
static char *buf_end  = NULL;

extern info cc_info;

static uint32_t mtrace_addr_st = CONFIG_MBASE;
static uint32_t mtrace_addr_ed = CONFIG_MBASE + CONFIG_MSIZE - 1;

void init_mtrace(){
#ifdef CONFIG_MTRACE
    mringbuf = (char *)calloc(CONFIG_MRING_SIZE * CONFIG_INSTBUF_SIZE, sizeof(char));
    cur_head = mringbuf;
    buf_end  = mringbuf + (CONFIG_MRING_SIZE - 1) * CONFIG_INSTBUF_SIZE;
	Log("MTRACE init done");
#endif
}

void set_mtrace(uint32_t st, uint32_t ed){
#ifndef CONFIG_MTRACE
    printf("this opt is closed in nemuconfig\n");
    return;
#endif
    mtrace_addr_st = st;
    mtrace_addr_ed = ed;
	printf("st: 0x%08x  ed: 0x%08x\n",mtrace_addr_st, mtrace_addr_ed);
}

void mtrace(){
	IFNDEF(CONFIG_MTRACE, return);
	if(BITS(cc_info.inst, 6, 0) == 0b0000011 || BITS(cc_info.inst, 6, 0) == 0b0100011){
		snprintf(cur_head, CONFIG_INSTBUF_SIZE, "%s", cc_info.disasm);
		if(cur_head == buf_end){
			cur_head = mringbuf; // set to start
		}
		else {
			cur_head += CONFIG_INSTBUF_SIZE;
		}
	}

}

void print_mtrace(){
#ifndef CONFIG_MTRACE
    printf("this opt is closed in nemuconfig\n");
    return;
#endif
    // this will not happen
    if(mringbuf == NULL){printf("mringbuf no init!\n");}

    printf("mtrace ranges from: 0x%08x to 0x%08x\n",mtrace_addr_st, mtrace_addr_ed);

    char *print_start_ptr = NULL;
    if(*(cur_head+1) == 0){ // in early stage
        print_start_ptr = mringbuf;
        while (print_start_ptr != cur_head) {
            printf("%s\n", print_start_ptr);
            print_start_ptr += CONFIG_INSTBUF_SIZE;
        }

    }else { // when covering happen
        print_start_ptr = cur_head;
        do{
            printf("%s\n", print_start_ptr);

            if(print_start_ptr == buf_end){
                print_start_ptr = mringbuf;
            }
            else {
                print_start_ptr += CONFIG_INSTBUF_SIZE;
            }
        } while(print_start_ptr != cur_head);
    }
}
