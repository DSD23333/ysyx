#include <common.h>
#include <memory/paddr.h>
#include <cpu/decode.h>
#include <nemu-utils/read_trace.h>

struct unit {
    const char *name;
    paddr_t paddr;
};

typedef struct unit unit;

#define UNIT_NUM 16
static unit dringbuf[UNIT_NUM] = {0};
static int head = 0;

void init_dtrace(){
}

void dtrace(const char *name, Decode *s){
#if defined(CONFIG_DTRACE)
    static int map_flag = 0;

    if(name != NULL && s == NULL){
        map_flag = 1;
        dringbuf[head].name = name;
        return;
    }

    if(s != NULL && name == NULL && map_flag == 1){
        map_flag = 0;
        dringbuf[head].paddr = s->pc;
        
        head = (head + 1) % UNIT_NUM;
    }
#endif
}

void print_dtrace(){
#ifndef CONFIG_DTRACE
    printf("dtrace opt is closed in menuconfig\n");
    return;
#endif

    if(dringbuf[UNIT_NUM - 1].paddr == 0){ 
        if(dringbuf[0].name == NULL && dringbuf[0].paddr == 0) {
            printf("no dtrace\n");
            return;
        }
        int print_head = 0;
        while (print_head != head) {
            if (dringbuf[print_head].name != NULL) {
                printf("device: %10s @", dringbuf[print_head].name);
                print_extern_disasm_line(dringbuf[print_head].paddr);
            }
            print_head++;
        }
    } 
    else {
        int print_head = head;
        int st = print_head;
        do {
            if (dringbuf[print_head].name != NULL) {
                printf("device: %10s @", dringbuf[print_head].name);
                print_extern_disasm_line(dringbuf[print_head].paddr);
            }
            print_head = (print_head + 1) % UNIT_NUM;
        } while(print_head != st);
    }
}
