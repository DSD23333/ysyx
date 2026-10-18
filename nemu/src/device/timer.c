#include <device/map.h>
#include <device/alarm.h>
#include <nemu-utils/timer.h>
#include <host/nemu-state.h>

static uint32_t *rtc_port_base = NULL;

static void rtc_io_handler(uint32_t offset, int len, bool is_write) {

    assert(offset == 0 || offset == 4);
    //NOTE: i believe this is a bug
    // if (!is_write && offset == 4) {
    //NOTE: i believe this is a bug

    if (!is_write) {
        uint64_t us = get_UNIX_time();

        //NOTE: little endian of 2 32bits reg
        rtc_port_base[0] = (uint32_t)us;
        rtc_port_base[1] = (uint32_t)(us >> 32);
    }
}

static void timer_intr() {
    if (nemu_state.state == NEMU_RUNNING) {
        extern void dev_raise_intr();
        dev_raise_intr();
    }
}

void init_timer() {
    //NOTE: a 8 bytes space -> 32 * 2 = 64 biits
    rtc_port_base = (uint32_t *)new_space(8);
    add_mmio_map("rtc", CONFIG_RTC_MMIO, rtc_port_base, 8, rtc_io_handler);
    add_alarm_handle(timer_intr);
}










