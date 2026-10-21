#include <NDL.h>
#include <SDL.h>
#include <stdio.h>
#include <string.h>

#define keyname(k) #k,

static const char *keyname[] = {
	"NONE",
	_KEYS(keyname)
};

int SDL_PushEvent(SDL_Event *ev) {
	return 0;
}

// NOTE: the idea of this public func is provided by ai, i mess up the API relationship
// the code of parsing NDL char[] is mine
static int _sdl_fetch_event(SDL_Event *event) {
	char buf[24];
	if (NDL_PollEvent(buf, sizeof(buf)) != 1) {
		return 0;
	}

	char key[16];
	sscanf(buf, "%*s %s\n", key);

	int idx = 0;
	for (idx = 0; idx < sizeof(keyname) / sizeof(char *); idx++) {
		if (strcmp(key, keyname[idx]) == 0) break;
	}

	if (strncmp(buf, "kd", 2) == 0) {
		event->type = SDL_KEYDOWN;
		event->key.type = SDL_KEYDOWN;
		event->key.keysym.sym = idx;
	} else if (strncmp(buf, "ku", 2) == 0) {
		event->type = SDL_KEYUP;
		event->key.type = SDL_KEYUP;
		event->key.keysym.sym = idx;
	} else {
		return 0;
	}

	return 1;
}

int SDL_PollEvent(SDL_Event *ev) {
	if (ev == NULL) return 0;
	return _sdl_fetch_event(ev);
}

int SDL_WaitEvent(SDL_Event *event) {
	if (event == NULL) return 0;

	while (_sdl_fetch_event(event) == 0) {
	}

	return 1;
}

int SDL_PeepEvents(SDL_Event *ev, int numevents, int action, uint32_t mask) {
	printf("%s no implement\n", __FUNCTION__);
	return 0;
}

uint8_t* SDL_GetKeyState(int *numkeys) {
	printf("%s no implement\n", __FUNCTION__);
	return NULL;
}
