#include <am.h>
#include <nemu.h>

void __am_timer_init() {
}

void __am_timer_uptime(AM_TIMER_UPTIME_T *uptime) {
    uint64_t time = 0;

    time += inl(RTC_ADDR); // the low 32bits
    time += ((uint64_t)inl(RTC_ADDR + 4)) << 32; // the hi 32bits

    uptime->us = time;
}

void __am_timer_UNIX(AM_TIMER_UNIX_T *unix_time){
    uint64_t time = 0;
    time += inl(RTC_ADDR + 8); // the low 32bits
    time += ((uint64_t)inl(RTC_ADDR + 12)) << 32; // the hi 32bits
	unix_time->tv_sec  = time / 1000000;
	unix_time->tv_usec = time % 1000000;
	return;
}

void __am_timer_rtc(AM_TIMER_RTC_T *rtc) {
    rtc->second = 0;
    rtc->minute = 0;
    rtc->hour   = 0;
    rtc->day    = 0;
    rtc->month  = 0;
    rtc->year   = 1900;
}
