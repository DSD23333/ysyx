#include <nemu-utils/timer.h>
#include <nemu-utils/disasm.h>
#include <nemu-utils/read_trace.h>

#include <host/difftest.h>
#include <host/nemu-state.h>
#include <cpu/decode.h>

#include <monitor/sdb/watchpoint.h>
#include <monitor/sdb/trace.h>
#include <device/device.h>

#include <locale.h>

CPU_state cpu = {};

uint64_t g_nr_guest_inst = 0;
static uint64_t g_timer  = 0; // unit: us

static void log_disasm(Decode *s) __attribute_used__;
static void log_disasm(Decode *s){
#if defined CONFIG_TRACE
    char *p = s->logbuf;
    p += snprintf(p, sizeof(s->logbuf), FMT_WORD ":", s->pc);
    int inst_len = s->snpc - s->pc;
    int i;
    uint8_t *inst = (uint8_t *)&s->isa.inst;
    for (i = inst_len - 1; i >= 0; i --) { // little endian
    	p += snprintf(p, 4, " %02x", inst[i]);
    }
	p += sprintf(p, " ");
    disassemble(p, s->logbuf + sizeof(s->logbuf) - p, s->pc, (uint8_t *)&s->isa.inst, inst_len);
#endif
}

static void check_wp() __attribute_used__;
static void check_wp(){
    int flag = update_wp();
    if(flag){
        if(nemu_state.state != NEMU_END && nemu_state.state != NEMU_ABORT){
            nemu_state.state = NEMU_STOP;
        }
    }
}

//NOTE: the Decode struct save the cc info well like the PC of inst
static void trace(Decode *_this, vaddr_t dnpc) __attribute_used__;
static void trace(Decode *_this, vaddr_t dnpc) {
#if defined CONFIG_LOG
    if(g_nr_guest_inst >= CONFIG_LOG_INST_ST && g_nr_guest_inst <= CONFIG_LOG_INST_ED){
        log_write("%s\n", _this->logbuf);
    }
#endif
    IFDEF(CONFIG_DEAD_LOOP_CAP, dead_loop_check(_this));
    IFDEF(CONFIG_ITRACE, itrace(_this->pc));
    IFDEF(CONFIG_MTRACE, mtrace(_this));
    IFDEF(CONFIG_ETRACE, etrace(_this));
    IFDEF(CONFIG_DTRACE, dtrace(NULL, _this->logbuf));
    IFDEF(CONFIG_FTRACE, ftrace(_this));
}

static void exec_once(Decode *s, vaddr_t pc) {
    s->pc = pc;
    s->snpc = pc;
    isa_exec_once(s);
	cpu.pc = s->dnpc;
}

static void execute(uint64_t n) {

    Decode s;
	IFDEF(CONFIG_TRACE, bool can_stdout = n <= 10);

    for (;n > 0; n --) {
        exec_once(&s, cpu.pc);

        g_nr_guest_inst ++;
		IFDEF(CONFIG_TRACE,      if(can_stdout) print_extern_disasm_line(s.pc));

        IFDEF(CONFIG_WATCHPOINT, check_wp());
        IFDEF(CONFIG_TRACE,      trace(&s, cpu.pc));
        IFDEF(CONFIG_DIFFTEST,   difftest_step(s.pc, cpu.pc));
        if (nemu_state.state != NEMU_RUNNING) break;

        IFDEF(CONFIG_DEVICE, device_update()); // every isnt later, call device to handle sth
    }
}

static void statistic() {
    IFNDEF(CONFIG_TARGET_AM, setlocale(LC_NUMERIC, ""));
#define NUMBERIC_FMT MUXDEF(CONFIG_TARGET_AM, "%", "%'") PRIu64
    Log("host time spent = " NUMBERIC_FMT " us", g_timer);
    Log("total guest instructions = " NUMBERIC_FMT, g_nr_guest_inst);
    if (g_timer > 0) Log("simulation frequency = " NUMBERIC_FMT " inst/s", g_nr_guest_inst * 1000000 / g_timer);
    else Log("Finish running in less than 1 us and can not calculate the simulation frequency");
}

void assert_fail_msg() {
    isa_reg_display();
    statistic();
}

/* Simulate how the CPU works. */
void cpu_exec(uint64_t n) {

    switch (nemu_state.state) {
        case NEMU_END: case NEMU_ABORT: case NEMU_QUIT:
            printf("Program execution has ended. To restart the program, exit NEMU and run again.\n");
            return;
        default: nemu_state.state = NEMU_RUNNING;
    }

    uint64_t timer_start = get_time();

    // n step
    execute(n);

    uint64_t timer_end = get_time();
    g_timer += timer_end - timer_start;

    switch (nemu_state.state) {
        case NEMU_STOP: printf("watchpoint may update, or we enter a dead loop, plz check\n"); break;
        case NEMU_RUNNING: nemu_state.state = NEMU_STOP; break;

        case NEMU_END: case NEMU_ABORT:
            Log("nemu: %s at pc = " FMT_WORD,
                (nemu_state.state == NEMU_ABORT ? ANSI_FMT("ABORT", ANSI_FG_RED) :
                    (nemu_state.halt_ret == 0 ? ANSI_FMT("HIT GOOD TRAP", ANSI_FG_GREEN) :
                     ANSI_FMT("HIT BAD TRAP", ANSI_FG_RED))),
                nemu_state.halt_pc);
            // fall through
        case NEMU_QUIT: statistic();
    }
}
