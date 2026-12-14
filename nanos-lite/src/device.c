#include <common.h>

#if defined(MULTIPROGRAM) && !defined(TIME_SHARING)
# define MULTIPROGRAM_//yield() //yield()
#else
# define MULTIPROGRAM_//yield()
#endif

size_t serial_write(const void *buf, size_t offset, size_t len) {
	// test
	//yield();

	for(size_t i = 0; i < len; i++){
		putch(*((char*)buf+i));
	}
	return len;
}








#define NAME(key) \
	[AM_KEY_##key] = #key,

static const char *keyname[256] __attribute__((used)) = {
	[AM_KEY_NONE] = "NONE",
	AM_KEYS(NAME)
};


size_t events_read(void *buf, size_t offset, size_t len) {
	// test
	//yield();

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

// FIXME: in sub programe we cant reach here
size_t dispinfo_read(void *buf, size_t offset, size_t len) {
	printf("we are in %s\n", __FUNCTION__);
	return snprintf(buf, len, "WIDTH:%d\nHEIGHT:%d", screen_w, screen_h);
}

size_t fbctl_write(const void *buf, size_t offset, size_t len){
	panic("func %s no implement\n", __FUNCTION__);
	return 0;
}

size_t fb_write(const void *buf, size_t offset, size_t len) {
	// test
	//yield();

	// NOTE: pass -1 in NDL once we finish the new data write then we need to AM write!
	if(len == -1){
		io_write(AM_GPU_FBDRAW, 0, 0, frame_buf, screen_w, screen_h, true);
		return 0;
	}

	// NOTE: len is the num of byte not uint32_t
	memcpy(frame_buf + offset, buf, len);

	return len;
}


static inline int num_len(int num){
	int len = 0;
	while (num) {
		num /= 10;
		len ++;
	}
	return len;
}

size_t sbctl_write(const void *buf, size_t offset, size_t len){

	printf("OS %s\n", buf);
	// we want the audio to  work
	int freq;
	int channels;
	int samples;
	//NOTE: use atoi in klib to parsing the buf we dont have scan
	//      we need to plus one to mv over the space.
	//      we need to pass buf like "xxx xxx xx" as convention
	freq = atoi(buf); 
	buf += num_len(freq) + 1;

	channels = atoi(buf); 
	buf += num_len(channels) + 1;

	samples = atoi(buf); 
	buf += num_len(samples);

	io_write(AM_AUDIO_CTRL, freq, channels, samples);
	return 0;
}

size_t sbctl_read(void *buf, size_t offset, size_t len){
	AM_AUDIO_STATUS_T audio_count = io_read(AM_AUDIO_STATUS);
	return snprintf(buf, len, "%d", audio_count.count);
}

size_t sb_write(const void *buf, size_t offset, size_t len){
	Area area;
	area.start = (char *)buf;
	area.end   = (char *)buf + len;

	io_write(AM_AUDIO_PLAY, area);
	return len;
}








void init_device() {
	Log("Initializing devices...");
	ioe_init();

	// read some device info and set to static var with AM API when OS init
	AM_GPU_CONFIG_T am_gpu = io_read(AM_GPU_CONFIG);
	screen_w = am_gpu.width; screen_h = am_gpu.height;
}



