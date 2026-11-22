#include <common.h>

#include <monitor/gdb/gdb.h>
#include <memory/paddr.h>
#include <cpu/cpu.h>

extern gdbstub_t gdbstub;

#define BP_NUM_MAX 16
#define WP_NUM_MAX 16

bp_t bp_slot[BP_NUM_MAX] = {0};
bp_t *last_bp = NULL;

bool set_bp(uint32_t addr){
	return false;
}

bp_t* is_bp(uint32_t addr){
	for(int i = 0; i < BP_NUM_MAX; i++){
		if(bp_slot[i].en == 1 && bp_slot[i].addr == addr){
			return &(bp_slot[i]);
		}
	}
	return NULL; // find no match bp
}

void reset_old_inst(bp_t *bp){

}

wp_t wp_slot[WP_NUM_MAX] = {0};
wp_t *last_wp = NULL;

bool set_wp(uint32_t addr, size_t len, bp_type_t type){
	for(int i = 0; i < WP_NUM_MAX; i++){
		if( wp_slot[i].en     == 0){
			wp_slot[i].en      = 1;
			wp_slot[i].addr    = addr;
			wp_slot[i].len     = len;
			wp_slot[i].type = type;

			return 1; // success
		}
	}
	return 0; // fail
}

wp_t* is_wp(uint32_t addr, size_t len, bp_type_t type){
	for(int i = 0; i < BP_NUM_MAX; i++){
		if(wp_slot[i].en == 1       &&
			wp_slot[i].addr == addr &&
			wp_slot[i].len  == len  &&
			wp_slot[i].type ==type
			){
			return &(wp_slot[i]);
		}
	}
	return NULL; // find no match bp

}

bool check_wp( uint32_t addr, size_t len, bool is_write){
	return false;
}

void gdb_mainloop(){
    if (!gdbstub_run(&gdbstub, NULL)) {
        Log("Fail to run in debug mode.\n");
    }

    gdbstub_close(&gdbstub);
	return;
};
