#include <common.h>
#include <monitor/gdb/gdb.h>
#include <memory/paddr.h>
#include <cpu/cpu.h>

extern gdbstub_t gdbstub;

#define BP_NUM_MAX 16

bp_t bp_slot[BP_NUM_MAX] = {0};

bool set_soft_bp(uint32_t addr){
	for(int i = 0; i < BP_NUM_MAX; i++){
		if( bp_slot[i].en == 1 && addr == bp_slot[i].addr){
			return 0; // fail, this addr bp already there
		}
	}
	for(int i = 0; i < BP_NUM_MAX; i++){
		if( bp_slot[i].en == 0){
			bp_slot[i].en = 1;
			bp_slot[i].addr = addr;
			bp_slot[i].old_inst = __inst_read(addr);
			paddr_write(addr, 4 , 0x00100073); // insert ebreak

			signal_spread_force();
			return 1; // success
		}
	}
	return 0; // fail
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
	paddr_write(bp->addr, 4, bp->old_inst);
	signal_spread_force();
}

// insert ebreak again since hostcall may replace it with original inst
void refresh_bp_slot(){
	for(int i = 0; i < BP_NUM_MAX; i++){
		if(bp_slot[i].en == 1)
			paddr_write(bp_slot[i].addr, 4 , 0x00100073); 
			// NOTE: do not signal_spread_force here !
	}
}



static inline void npc_check_wp(struct emu *emu,
                                uint64_t addr,
                                size_t len,
                                bool is_write)
{
    // if (!emu->wp_is_set)
    //     return;
    // if (emu->wp_type == WP_WRITE && !is_write)
    //     return;
    // if (emu->wp_type == WP_READ && is_write)
    //     return;
    // if (addr < emu->wp_addr + emu->wp_len && emu->wp_addr < addr + len)
    //     emu->wp_hit = true;
}




void gdb_mainloop(){
    if (!gdbstub_run(&gdbstub, NULL)) {
        Log("Fail to run in debug mode.\n");
    }

    gdbstub_close(&gdbstub);
	sim_exit();
	return;
};
