#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <common.h>
#include <memory/paddr.h>

#define BUF_SIZE 64
struct unit{
    const char *name;
    char disasm_inst[BUF_SIZE];
};

typedef struct unit unit ;

#define UNIT_NUM 16
#define UNIT_SIZE sizeof(unit)

static unit *dringbuf = NULL;
static unit *cur_head = NULL;
static unit *buf_end = NULL;

void init_dtrace(){
    dringbuf = calloc(UNIT_NUM, UNIT_SIZE);
    cur_head = dringbuf;
    buf_end  = dringbuf + (UNIT_NUM - 1);
}

//NOTE: in a complete trace operation this func will be call twice.
// one is in map.c for map->name 
// other is in cpu-exec.c for logbuf
void dtrace(const char *name, char *logbuf){
#if defined(CONFIG_DTRACE)
	static int map_flag = 0;

    if(name != NULL && logbuf == NULL){
		map_flag = 1;
        cur_head->name = name;
        return;
    }

	if(logbuf != NULL && name == NULL && map_flag == 1){
		map_flag = 0;

		snprintf(cur_head->disasm_inst, UNIT_SIZE, "%s", logbuf);
		if(cur_head == buf_end){
			cur_head = dringbuf; // set to start
		}
		else {
			cur_head += 1;
		}
	}

#endif
}

void print_dtrace(){
#ifndef CONFIG_DTRACE
    printf("dtrace opt is closed in menuconfig\n");
    return;
#endif

    // this will not happen
    if(dringbuf == NULL){printf("dringbuf no init!\n");}

    unit *print_start_ptr = NULL;
    if(cur_head->name == NULL){ // in early stage
        print_start_ptr = dringbuf;
        while (print_start_ptr != cur_head) {
            printf("device: %10s @%s\n", print_start_ptr->name, print_start_ptr->disasm_inst );
            print_start_ptr += 1;
        }

    }else { // when covering happen
        print_start_ptr = cur_head;
        do{
            printf("device: %10s @%s\n", print_start_ptr->name, print_start_ptr->disasm_inst );

            if(print_start_ptr == buf_end){
                print_start_ptr = dringbuf;
            }
            else {
                print_start_ptr += 1;
            }
        } while(print_start_ptr != cur_head);
    }
}
