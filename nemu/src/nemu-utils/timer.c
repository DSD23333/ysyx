#include <common.h>
#include <sys/time.h>

static uint64_t boot_time = 0;

uint64_t get_UNIX_time() {
	struct timeval now;
	gettimeofday(&now, NULL);
	uint64_t us = now.tv_sec * 1000000 + now.tv_usec;
	return us;
}

uint64_t get_time() {
	if (boot_time == 0) boot_time = get_UNIX_time();
	uint64_t now = get_UNIX_time();
	return now - boot_time;
}

void init_rand() {
	srand(get_UNIX_time());
}
