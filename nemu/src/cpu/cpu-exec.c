/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include "utils.h"
#include <cpu/cpu.h>
#include <cpu/decode.h>
#include <cpu/difftest.h>

#include <monitor/sdb/watchpoint.h>
#include <monitor/sdb/expr.h>
#include <monitor/sdb/trace.h>

#include <locale.h>
#include <readline/readline.h>
#include <stdio.h>

#define MAX_INST_TO_PRINT 10

// global struct
CPU_state cpu = {};

uint64_t g_nr_guest_inst = 0;
static uint64_t g_timer = 0; // unit: us
static bool g_print_step = false;

void device_update();

//NOTE: wp related job is done here.
static void check_wp()__attribute_used__;
static void check_wp(){
    int flag = update_wp();
    if(flag){
        if(nemu_state.state != NEMU_END && nemu_state.state != NEMU_ABORT){
            nemu_state.state = NEMU_STOP;
        }
    }
}

//NOTE: trace & diff-test related job is done here.
int is_mem_op = 0;
int is_device = 0;
static void trace(Decode *_this, vaddr_t dnpc)__attribute_used__;
static void trace(Decode *_this, vaddr_t dnpc) {

    // stdout when step num not too much
    if (g_print_step) { IFDEF(CONFIG_ITRACE, puts(_this->logbuf)); }

    // Log the inst
#if defined CONFIG_LOG
    if(g_nr_guest_inst >= CONFIG_TRACE_START && g_nr_guest_inst <= CONFIG_TRACE_END){
        log_write("%s\n", _this->logbuf);
    }
#endif

    IFDEF(CONFIG_DEAD_LOOP_CAP, dead_loop_check(_this));

    // itrace
    IFDEF(CONFIG_IRINGBUF, itrace(_this->logbuf));

#if defined CONFIG_MRINGBUF
    if(is_mem_op == 1) {
        mtrace(_this->logbuf);
        is_mem_op = 0; // reset!
    }
#endif

#if defined CONFIG_DTRACE
    // dtrace
    if(is_device){
        dtrace(NULL, _this->logbuf);
        is_device = 0;
    }
#endif

    IFDEF(CONFIG_FTRACE, ftrace(_this));
}

static void diff_test(Decode *_this, vaddr_t dnpc)__attribute_used__;
static void diff_test(Decode *_this, vaddr_t dnpc){
    difftest_step(_this->pc, dnpc);
}

static void exec_once(Decode *s, vaddr_t pc) {

    s->pc = pc;
    s->snpc = pc;
    isa_exec_once(s); // this go to ISA level code to handle, diff isa has diff way
    cpu.pc = s->dnpc; // always use dnpc to update NOTE: the s->pc has not updated which can serve as old pc in trace or check func

#ifdef CONFIG_ITRACE
    char *p = s->logbuf;

    // write the pc in
    p += snprintf(p, sizeof(s->logbuf), FMT_WORD ":", s->pc);
    int inst_len = s->snpc - s->pc;
    int i;
    uint8_t *inst = (uint8_t *)&s->isa.inst;

#ifdef CONFIG_ISA_x86
    for (i = 0; i < ilen; i ++) {
#else
    for (i = inst_len - 1; i >= 0; i --) { // little endian
#endif
    // write the inst in
    p += snprintf(p, 4, " %02x", inst[i]);
    }

    // NOTE: in RV this make no sense====================
    int inst_len_max = MUXDEF(CONFIG_ISA_x86, 8, 4);
    int space_len = inst_len_max - inst_len;
    if (space_len < 0) space_len = 0;
    space_len = space_len * 3 + 1;
    memset(p, ' ', space_len);
    p += space_len;
    // NOTE: in RV this make no sense====================

    void disassemble(char *str, int size, uint64_t pc, uint8_t *code, int nbyte);

    disassemble(p, s->logbuf + sizeof(s->logbuf) - p,
        MUXDEF(CONFIG_ISA_x86, s->snpc, s->pc), (uint8_t *)&s->isa.inst, inst_len);

#endif
}

static void execute(uint64_t n) {

    Decode s;

    for (;n > 0; n --) {
        exec_once(&s, cpu.pc);
        g_nr_guest_inst ++;

        IFDEF(CONFIG_WATCHPOINT, check_wp());
        IFDEF(CONFIG_TRACE, trace(&s, cpu.pc));
        IFDEF(CONFIG_DIFFTEST, diff_test(&s, cpu.pc));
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

//NOTE: this is used in debug.h (ASSERT macro)
void assert_fail_msg() {
    isa_reg_display();
    statistic();
}

/* Simulate how the CPU works. */
void cpu_exec(uint64_t n) {

    // when step is not too much it printed
    g_print_step = (n < MAX_INST_TO_PRINT);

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
