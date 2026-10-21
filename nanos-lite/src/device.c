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
	size_t count = 0;
	AM_INPUT_KEYBRD_T am_k;
	am_k = io_read(AM_INPUT_KEYBRD);
	if(am_k.keycode != AM_KEY_NONE){
		count = snprintf(buf, len, "%s %s\n", am_k.keydown?"kd":"ku", keyname[am_k.keycode]);
	}
	return count;
}

uint32_t *frame_buf = NULL; // init with malloc in fs.c
static int screen_w = 0;
static int screen_h = 0;

size_t dispinfo_read(void *buf, size_t offset, size_t len) {
	return snprintf(buf, len, "WIDTH:%d\nHEIGHT:%d", screen_w, screen_h);
	return 0;
}

size_t fbctl_write(const void *buf, size_t offset, size_t len){
	panic("func %s no implement\n", __FUNCTION__);
	return 0;
}

size_t fb_write(const void *buf, size_t offset, size_t len) {

	// NOTE: pass -1 in NDL once we finish the new data write then we need to AM write!
	if(len == -1){
		io_write(AM_GPU_FBDRAW, 0, 0, frame_buf, screen_w, screen_h, true);
		return 0;
	}

	// NOTE: len is the num of byte not uint32_t
	memcpy(frame_buf + offset, buf, len);

	return len;
}

void init_device() {
	Log("Initializing devices...");
	ioe_init();

	// read some device info with AM API when OS init
	AM_GPU_CONFIG_T am_gpu = io_read(AM_GPU_CONFIG);
	screen_w = am_gpu.width; screen_h = am_gpu.height;
}



