#include <NDL.h>
#include <SDL.h>
#include <stdio.h>

#define keyname(k) #k,

static const char *keyname[] = {
	"NONE",
	_KEYS(keyname)
};

int SDL_PushEvent(SDL_Event *ev) {
	printf("%s no implement", __FUNCTION__);
	return 0;
}

int SDL_PollEvent(SDL_Event *ev) {
	printf("%s no implement", __FUNCTION__);
	return 0;
}

int SDL_WaitEvent(SDL_Event *event) {
	printf("%s no implement", __FUNCTION__);
	return 1;
}

int SDL_PeepEvents(SDL_Event *ev, int numevents, int action, uint32_t mask) {
	printf("%s no implement", __FUNCTION__);
	return 0;
}

uint8_t* SDL_GetKeyState(int *numkeys) {
	printf("%s no implement", __FUNCTION__);
	return NULL;
}
