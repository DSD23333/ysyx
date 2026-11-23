#include <common.h>
#include <gdbstub.h>

#include <cpu/cpu.h>
#include <memory/paddr.h>
#include <host/nemu-state.h>
#include <monitor/gdb/gdb.h>
#include <errno.h>

gdbstub_t gdbstub = {0};
arch_info_t arch_info = {
	.target_desc = TARGET_RV32,
	.smp         = 1,
	.reg_num     = 33,
};

static size_t nemu_get_reg_bytes(int regno __attribute__((unused)))
{
	// note: hardcode to rv32
    return 4;
}

static int nemu_read_reg(void *args, int regno, void *reg_value)
{
    if (regno < 0 || regno > 32)
        return EFAULT;

    if (regno == 32) {
        memcpy(reg_value, &(cpu.pc),         4);
    } else {
        memcpy(reg_value, &(cpu.gpr[regno]), 4);
    }
    return 0;

}

static int nemu_write_reg(void *args, int regno, void *data)
{
	if (regno < 0 || regno > 32){
        return EFAULT;
	}

	uint32_t debug_data = *(uint32_t *)data;
    if (regno == 32) {
		cpu.pc = debug_data;
    } else {
		cpu.gpr[regno] = debug_data;
    }

    return 0;
}

static int nemu_read_mem(void *args, size_t addr, size_t len, void *val)
{
	if (addr - CONFIG_MBASE > CONFIG_MSIZE || len > CONFIG_MBASE + CONFIG_MSIZE - addr){
        return EFAULT;
	}

	uint8_t *target_addr = guest_to_host(addr);
    memcpy(val, target_addr, len);
	return 0;
}

static int nemu_write_mem(void *args, size_t addr, size_t len, void *val)
{
	if (addr - CONFIG_MBASE > CONFIG_MSIZE || len > CONFIG_MBASE + CONFIG_MSIZE - addr){
        return EFAULT;
	}

	uint8_t *target_addr = guest_to_host(addr);
    memcpy(target_addr, val, len);
	return 0;
}

static gdb_action_t nemu_stepi(void *args){
	cpu_exec(1);
    return ACT_RESUME;
}

static gdb_action_t nemu_cont(void *args){
	cpu_exec(-1);
    return ACT_RESUME;

}

static int nemu_set_bp(void *args, size_t addr, size_t len, bp_type_t type){
    switch (type) {
    case BP_SOFTWARE:
    case BP_HARDWARE:
		if(!set_bp(addr))
			return EBUSY;
        return 0;
    case WP_WRITE:
    case WP_READ:
	case WP_ACCESS:
		if (len == 0 || addr + len - 1 > CONFIG_MBASE + CONFIG_MSIZE - 1)
			return EFAULT;
		if(!set_wp(addr, len, type))
			return EBUSY;
		return 0;
    default:
        return ENOTSUP;
    }
}

static int nemu_del_bp(void *args, size_t addr, size_t len, bp_type_t type){
	bp_t *bp = is_bp(addr);
	wp_t *wp = is_wp(addr, len, type);

    switch (type) {
    	case BP_SOFTWARE:
    	case BP_HARDWARE:
			if (bp == NULL)
				return ENOENT;
			reset_old_inst(bp); // this is necessary
			bp->en = 0;
    		return 0;
    	case WP_WRITE:
    	case WP_READ:
    	case WP_ACCESS:
			if(wp == NULL)
				return ENOENT;
			wp->en = 0;
			return 0;
    	default:
    	    return ENOTSUP;
    }
}

static bool nemu_wp_hit(void *args, size_t *addr, bp_type_t *type){
	extern wp_t *last_wp;
	if(last_wp != NULL){
		*addr = last_wp->addr;
		*type = last_wp->type;
		last_wp = NULL;
    	return true;
	}
	return false;
}

static void nemu_on_interrupt(void *args){
	set_nemu_state(NEMU_STOP, cpu.pc, cpu.gpr[10]);
}

static int nemu_usr_func(void *args){
	Log("you pass cmd <%s> form gdb", (char *)args);
	char *str = (char *)args;
	switch (str[0]) {
		case 's' : printf("plz inplement save\n"); break;
		case 'l' : printf("plz inplement load\n"); break;
	}

	return 0;
}

struct target_ops emu_ops = {
    .cont          = nemu_cont,
    .stepi         = nemu_stepi,
    .get_reg_bytes = nemu_get_reg_bytes,
    .read_reg      = nemu_read_reg,
    .write_reg     = nemu_write_reg,
    .read_mem      = nemu_read_mem,
    .write_mem     = nemu_write_mem,
    .set_bp        = nemu_set_bp,
    .del_bp        = nemu_del_bp,
    .wp_hit        = nemu_wp_hit,
    .on_interrupt  = nemu_on_interrupt,
	.usr_func      = nemu_usr_func,
};


int init_gdb(char* com){
	Log("gdb com [%s]", com);

    if (!gdbstub_init(&gdbstub, &emu_ops, arch_info, com)) {
        Log("Fail to create socket.\n");
        return 0;
    }
	return 1; // success
}



