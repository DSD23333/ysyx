#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <fcntl.h>

static int evtdev = -1;
static int fbdev = -1;
static int screen_w = 0, screen_h = 0;

static uint64_t base_usec  = 0;
static struct timeval UNIX_time;
// NOTE: NDL_GetTicks ret porgram time
uint32_t NDL_GetTicks() {
	gettimeofday(&UNIX_time, NULL);
	uint64_t now = UNIX_time.tv_sec * 1000000 + UNIX_time.tv_usec;
	return (now - base_usec) / 1000;
}


static int event_fd;
// 读出一条事件信息, 将其写入`buf`中, 最长写入`len`字节
// 若读出了有效的事件, 函数返回1, 否则返回0
int NDL_PollEvent(char *buf, int len) {
	read(event_fd, buf, len);
	// TODO:
	if(1){
		return 0;
	}
	return 0;
}

void NDL_OpenCanvas(int *w, int *h) {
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
}

void NDL_OpenAudio(int freq, int channels, int samples) {
}

void NDL_CloseAudio() {
}

int NDL_PlayAudio(void *buf, int len) {
	return 0;
}

int NDL_QueryAudio() {
	return 0;
}

int NDL_Init(uint32_t flags) {
	// time init
	gettimeofday(&UNIX_time, NULL);
	base_usec  = UNIX_time.tv_sec * 1000000 + UNIX_time.tv_usec;
	// open /dev/event file
	event_fd = open("/dev/event", O_RDONLY, S_IRUSR);
	printf("file fd = %d\n", event_fd);

	if (getenv("NWM_APP")) {
		evtdev = 3;
	}
	return 0;
}

void NDL_Quit() {
}
