#include <device/map.h>
#include <device/alarm.h>
#include <nemu-utils/timer.h>
#include <host/nemu-state.h>

static uint32_t *rtc_port_base = NULL;

static void rtc_io_handler(uint32_t offset, int len, bool is_write) {

    assert(offset == 0 || offset == 4 || offset == 8 || offset == 12);

    if (!is_write) {

        uint64_t program_us = get_time();
        //NOTE: little endian of 2 32bits reg
        rtc_port_base[0] = (uint32_t) program_us;
        rtc_port_base[1] = (uint32_t)(program_us >> 32);

        uint64_t UNIX_us    = get_UNIX_time();
        rtc_port_base[2] = (uint32_t) UNIX_us;
        rtc_port_base[3] = (uint32_t)(UNIX_us >> 32);
    }
}

static void timer_intr() {
    if (nemu_state.state == NEMU_RUNNING) {
        extern void dev_raise_intr();
        dev_raise_intr();
    }
}

void init_timer() {
	// NOTE: the first  8 byte(64bits) is for program_us
	// NOTE: the second 8 byte(64bits) is for UNIX_us
    rtc_port_base = (uint32_t *)new_space(8 + 8);
    add_mmio_map("rtc", CONFIG_RTC_MMIO, rtc_port_base, 8 + 8, rtc_io_handler);
    add_alarm_handle(timer_intr);
}
