#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <fcntl.h>
#include <assert.h>

static int evtdev = -1;
static int fbdev = -1;

// TODO: are these window size??
static int screen_w = 0, screen_h = 0;
static int canvas_w = 0, canvas_h = 0;

static uint64_t base_usec	= 0;
static struct timeval UNIX_time;


// NOTE: NDL_GetTicks ret porgram time
uint32_t NDL_GetTicks() {
	gettimeofday(&UNIX_time, NULL);
	uint64_t now = UNIX_time.tv_sec * 1000000 + UNIX_time.tv_usec;
	uint32_t ticks = (now - base_usec) / 1000;
	return ticks; // ms
}


// 读出一条事件信息, 将其写入`buf`中, 最长写入`len`字节
// 若读出了有效的事件, 函数返回1, 否则返回0
static int event_fd;
int NDL_PollEvent(char *buf, int len) {
	size_t count = read(event_fd, buf, len);
	if(count != 0){
		// printf("%s", buf);
		return 1;
	}
	return 0;
}





// 打开一张(*w) X (*h)的画布
// 如果*w和*h均为0, 则将系统全屏幕作为画布, 并将*w和*h分别设为系统屏幕的大小
void NDL_OpenCanvas(int *w, int *h) {
	if(*w * *h > screen_w * screen_h) {
		printf("error, canvas size > than screen size\n");
		return;
	}
	if(*w == 0 && *h == 0) {
		canvas_h = screen_h; canvas_w = screen_w;
		*w = screen_w; *h = screen_h;
	}
	else {
		canvas_h = *h; canvas_w = *w;
	}
	printf("canvas_h = %d canvas_w = %d\n", canvas_h, canvas_w);



	if (getenv("NWM_APP")) {
		int fbctl = 4;
		fbdev = 5;
		screen_w = *w; screen_h = *h;
		char buf[64];
		int len = sprintf(buf, "%d %d", screen_w, screen_h);
		// let NWM resize the window and create the frame buffer
		write(fbctl, buf, len);
		while (1) {
			// 3 = evtdev
			int nread = read(3, buf, sizeof(buf) - 1);
			if (nread <= 0) continue;
			buf[nread] = '\0';
			if (strcmp(buf, "mmap ok") == 0) break;
		}
		close(fbctl);
	}
}

void NDL_DrawRect(uint32_t *pixels, int x, int y, int w, int h) {

	if(x < 0 || y  < 0 || h <= 0 || w <= 0) {
		printf("error args in %s\n", __FUNCTION__);
		assert(0);
	}

	for(int i = 0; i < h; i++){
		lseek(5, (y+i) * screen_w + x, SEEK_SET);
		write(5, pixels+ i*w, w*4);
	}

	// pass -1 to OS, call it to io_write as convention!!!
	write(5, pixels, -1);
}





void NDL_OpenAudio(int freq, int channels, int samples) {
	char buf[16];
	snprintf(buf, 16, "%d %d %d", freq, channels, samples);
	FILE *fp = fopen("/dev/sbctl", "w");
	fwrite(buf, 16, 1, fp);
	fclose(fp);
}

void NDL_CloseAudio() {
	// do nothing audio reset job is done in AM "before" we open a new audio system
}

int NDL_PlayAudio(void *buf, int len) {
	FILE *fp = fopen("/dev/sb", "w");
	size_t count = fwrite(buf, len, 1, fp);
	fclose(fp);
	return count;
}

int NDL_QueryAudio() {
	char buf[16];
	FILE *fp = fopen("/dev/sbctl", "r");
	fwrite(buf, 16, 1, fp);
	fclose(fp);
	return atoi(buf);
}




int NDL_Init(uint32_t flags) {
	// time init
	gettimeofday(&UNIX_time, NULL);
	base_usec	= UNIX_time.tv_sec * 1000000 + UNIX_time.tv_usec;

	// open /dev/event file for key recv
	// NOTE: flag and mode is useless in nanos-lite
	event_fd = open("/dev/event", O_RDONLY, S_IRUSR);

	// get NEMU screen size
	char display_info[24];
	int fd = open("/proc/dispinfo", O_RDONLY, S_IRUSR);
	read(fd, display_info, 24);
	sscanf(display_info, "WIDTH:%d\nHEIGHT:%d", &screen_w, &screen_h);
	printf("screen size: w%d h%d \n", screen_w, screen_h);
	close(fd);
	
	

	// ???
	if (getenv("NWM_APP")) {
		evtdev = 3;
	}
	return 0;
}

void NDL_Quit() {
}
