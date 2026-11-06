#include <common.h>
#include <gdbstub.h>
#include <Vtop.h>
extern Vtop* top;
#include <cpu/cpu.h>
#include <reg/reg.h>
#include <memory/paddr.h>
#include <host/npc-state.h>

gdbstub_t gdbstub = {0};
arch_info_t arch_info = {
	.target_desc = TARGET_RV32,
	.smp         = 1,
	.reg_num     = 33,
};

static size_t npc_get_reg_bytes(int regno __attribute__((unused)))
{
    return 4; // note: hardcode to rv32
}

static int npc_read_reg(void *args, int regno, void *reg_value)
{
    if (regno < 0 || regno > 32)
        return EFAULT;

    if (regno == 32) {
        memcpy(reg_value, &(top->PC),               4);
    } else {
        memcpy(reg_value, &(top->registers[regno]), 4);
    }
    return 0;
}

static int npc_write_reg(void *args, int regno, void *data)
{
    if (regno < 0 || regno > 32)
        return EFAULT;

	uint32_t debug_data = *(uint32_t *)data;
    if (regno == 32) {
		debug_write_pc(debug_data);
    } else {
		debug_write_reg(debug_data, regno);
    }

    return 0;
}

static int npc_read_mem(void *args, size_t addr, size_t len, void *val)
{
    if (addr - CONFIG_MBASE > CONFIG_MSIZE || len > CONFIG_MBASE + CONFIG_MSIZE - addr)
        return EFAULT;
	debug_mem_read(addr, len, val);
    return 0;
}

static int npc_write_mem(void *args, size_t addr, size_t len, void *val)
{
    if (addr - CONFIG_MBASE > CONFIG_MSIZE || len > CONFIG_MBASE + CONFIG_MSIZE - addr)
        return EFAULT;
	debug_mem_write(addr, len, val);
    return 0;
}

static gdb_action_t npc_stepi(void *args)
{
    // emu->wp_hit = false; TODO: reset the possible bp wp trigger cond
	cpu_exec(1);
    return ACT_RESUME;
}

static int emu_set_bp(void *args, size_t addr, size_t len, bp_type_t type)
{
    struct emu *emu = (struct emu *) args;

    switch (type) {
    case BP_SOFTWARE:
    case BP_HARDWARE:
        return 0;
	// TODO: case of wp
    default:
        return ENOTSUP;
    }
}
// TODO:
static bool npc_wp_hit(void *args, size_t *addr, bp_type_t *type)
{
    return false;
}
static void npc_on_interrupt(void *args)
{
	set_npc_state(NPC_STOP, top->PC, 0);
}



struct target_ops emu_ops = {
    .cont          = NULL,
    .stepi         = npc_stepi,
    .get_reg_bytes = npc_get_reg_bytes,
    .read_reg      = npc_read_reg,
    .write_reg     = npc_read_reg,
    .read_mem      = npc_read_mem,
    .write_mem     = npc_write_mem,
    .set_bp        = NULL,
    .del_bp        = NULL,
    .wp_hit        = npc_wp_hit,
    .on_interrupt  = npc_on_interrupt,
};


int init_gdb(char* com){
	Log("gdb com [%s]", com);

    if (!gdbstub_init(&gdbstub, &emu_ops, arch_info, com)) {
        Log("Fail to create socket.\n");
        return 0;
    }
	return 1; // success
}



