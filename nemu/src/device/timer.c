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

#include <device/map.h>
#include <device/alarm.h>
#include <utils.h>
#include <stdio.h>

static uint32_t *rtc_port_base = NULL;

//FIXME:
// since in riscv32 every time can only call lw inst which is uint32_t.
// ok 32bits but once u want to recv one 32bits of 64bits
// the rtc_port_base[0] and rtc_port_base[1] both update 
// but we can jsut read 32bits (one reg) at once.
// so we need to call lw another time to get the other hi/low 32reg.
// but in second time the hi/low 32reg cant fit the first time low/hi 32reg
// the combination of them was gen at diff time.
//FIXME:
static void rtc_io_handler(uint32_t offset, int len, bool is_write) {

    assert(offset == 0 || offset == 4);
    //NOTE: i believe this is a bug
    // if (!is_write && offset == 4) {
    //NOTE: i believe this is a bug

    if (!is_write) {
        uint64_t us = get_time();

        //NOTE: little endian of 2 32bits reg
        rtc_port_base[0] = (uint32_t)us;
        rtc_port_base[1] = (uint32_t)(us >> 32);
    }
}

#ifndef CONFIG_TARGET_AM
static void timer_intr() {
    if (nemu_state.state == NEMU_RUNNING) {
        extern void dev_raise_intr();
        dev_raise_intr();
    }
}
#endif

void init_timer() {
    //NOTE: a 8 bytes space -> 32 * 2 = 64 biits
    rtc_port_base = (uint32_t *)new_space(8);
#ifdef CONFIG_HAS_PORT_IO
    add_pio_map ("rtc", CONFIG_RTC_PORT, rtc_port_base, 8, rtc_io_handler);
#else
    add_mmio_map("rtc", CONFIG_RTC_MMIO, rtc_port_base, 8, rtc_io_handler);
#endif
    IFNDEF(CONFIG_TARGET_AM, add_alarm_handle(timer_intr));
}










