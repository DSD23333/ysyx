#include <common.h>
#include <gdbstub.h>
#include <cpu/cpu.h>
#include <memory/paddr.h>
#include <host/nemu-state.h>
#include <monitor/gdb/gdb.h>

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

}

static int npc_write_reg(void *args, int regno, void *data)
{

}

static int npc_read_mem(void *args, size_t addr, size_t len, void *val)
{

}

static int npc_write_mem(void *args, size_t addr, size_t len, void *val)
{

}

static gdb_action_t npc_stepi(void *args){

}

static gdb_action_t npc_cont(void *args)
{

}


static int npc_set_bp(void *args, size_t addr, size_t len, bp_type_t type)
{

}

static int npc_del_bp(void *args, size_t addr, size_t len, bp_type_t type)
{

}

static bool npc_wp_hit(void *args, size_t *addr, bp_type_t *type)
{

}
static void npc_on_interrupt(void *args)
{
	set_nmeu_state(NEMU_STOP, top->PC, top->registers[10]);
}


static int npc_usr_func(void *args){
	Log("you pass cmd <%s>", (char *)args);
	char *str = (char *)args;
	switch (str[0]) {
		case 's' : ; break;
		case 'l' : ; break;
	}

	return 0;
}

struct target_ops emu_ops = {
    .cont          = npc_cont,
    .stepi         = npc_stepi,
    .get_reg_bytes = npc_get_reg_bytes,
    .read_reg      = npc_read_reg,
    .write_reg     = npc_write_reg,
    .read_mem      = npc_read_mem,
    .write_mem     = npc_write_mem,
    .set_bp        = npc_set_bp,
    .del_bp        = npc_del_bp,
    .wp_hit        = npc_wp_hit,
    .on_interrupt  = npc_on_interrupt,
	.usr_func      = npc_usr_func,
};


int init_gdb(char* com){
	Log("gdb com [%s]", com);

    if (!gdbstub_init(&gdbstub, &emu_ops, arch_info, com)) {
        Log("Fail to create socket.\n");
        return 0;
    }
	return 1; // success
}



