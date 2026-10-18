#include <common.h>

#if defined(MULTIPROGRAM) && !defined(TIME_SHARING)
# define MULTIPROGRAM_YIELD() yield()
#else
# define MULTIPROGRAM_YIELD()
#endif

#define NAME(key) \
	[AM_KEY_##key] = #key,

static const char *keyname[256] __attribute__((used)) = {
	[AM_KEY_NONE] = "NONE",
	AM_KEYS(NAME)
};

// NOTE: offset and len is useless in stdout and stderr
size_t serial_write(const void *buf, size_t offset, size_t len) {
	for(size_t i = 0; i < len; i++){
		putch(*((char*)buf+i));
	}
	return len;
}

size_t events_read(void *buf, size_t offset, size_t len) {
	AM_INPUT_KEYBRD_T am_k;
	am_k = io_read(AM_INPUT_KEYBRD);
	if(am_k.keydown){
		printf("kd = %d code = %d\n", am_k.keydown, am_k.keycode);
	}

	// TODO:ret num of bytes read in
	return 0;
}

size_t dispinfo_read(void *buf, size_t offset, size_t len) {
	return 0;
}

size_t fb_write(const void *buf, size_t offset, size_t len) {
	return 0;
}

void init_device() {
	Log("Initializing devices...");
	ioe_init();
}
