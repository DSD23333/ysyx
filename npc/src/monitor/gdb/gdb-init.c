#include <common.h>
#include <gdbstub.h>
#include <Vtop.h>
extern Vtop* top;
#include <cpu/cpu.h>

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

    if (regno == 32) {
        // memcpy(&top->pc, data, REGSZ);
    } else {
        // memcpy(&top->x[regno], data, REGSZ);
    }

	signal_spread_force();

    return 0;
}

struct target_ops emu_ops = {
    .get_reg_bytes = npc_get_reg_bytes,
    .read_reg      = npc_read_reg,
    .write_reg     = NULL,
    .read_mem      = NULL,
    .write_mem     = NULL,
    .cont          = NULL,
    .stepi         = NULL,
    .set_bp        = NULL,
    .del_bp        = NULL,
    .wp_hit        = NULL,
    .on_interrupt  = NULL,
};


int init_gdb(char* com){
	Log("gdb com [%s]", com);

    if (!gdbstub_init(&gdbstub, &emu_ops, arch_info, com)) {
        fprintf(stderr, "Fail to create socket.\n");
        return -1;
    }

	return 0;
}
