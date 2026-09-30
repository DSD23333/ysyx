#include <stdint.h>
#include <stdlib.h>
#include  <sys/time.h>


static uint64_t boot_time = 0;

static uint64_t get_time_internal() {

  struct timeval now;
  gettimeofday(&now, NULL);
  uint64_t us = now.tv_sec * 1000000 + now.tv_usec;

  return us;
}

uint32_t get_time(int idx) {
  if (boot_time == 0) boot_time = get_time_internal();
  uint64_t now = get_time_internal();

  int shift = idx * 32;
  return (uint32_t)((now - boot_time) >> shift);
}
