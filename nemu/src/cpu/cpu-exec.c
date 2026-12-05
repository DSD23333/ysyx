#include <nemu-utils/timer.h>

#include <host/difftest.h>
#include <host/nemu-state.h>
#include <cpu/decode.h>

#include <monitor/gdb/gdb.h>
#include <device/device.h>

CPU_state cpu = { 0 };

uint64_t g_nr_guest_inst = 0;
static uint64_t g_timer  = 0; // unit: us

static void exec_once(Decode *s, vaddr_t pc) {
	// NOTE: this can opt( rm the Decode type?? )
    s->pc = pc;
    s->snpc = pc;
    isa_exec_once(s);
	cpu.pc = s->dnpc;
}

static void execute(uint64_t n) {
    Decode s;

    for (;n > 0; n --) {
        exec_once(&s, cpu.pc);
        g_nr_guest_inst ++;
        if (nemu_state.state != NEMU_RUNNING) break;

		IFDEF(CONFIG_DIFFTEST, difftest_step(s.pc, s.dnpc));
        IFDEF(CONFIG_DEVICE, device_update());
    }
}

static void statistic() {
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
		case NEMU_STOP:{
					Log("NENU stops"); break;
					// bp logic
					extern bp_t *last_bp;
					if(last_bp != NULL) {
						last_bp = NULL; // reset 
					}

					// wp logic
					extern wp_t *last_wp;
					if(last_wp != NULL) {
					}
					
					break;
					   }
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
