#include <NDL.h>
#include <SDL.h>
#include <stdio.h>
#include <string.h>

#define keyname(k) #k,

static const char *keyname[] = {
	"NONE",
	_KEYS(keyname)
};

extern void CallbackHelper();




int SDL_PushEvent(SDL_Event *ev) {
	return 0;
}

// NOTE: the idea of this public func is provided by ai, i mess up the API relationship
// the code of parsing NDL char[] is mine
// the keystate array is for SDL_GetKeyState
#define MAX_KEYS 256
static uint8_t keystate[MAX_KEYS] = {0};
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

		if (idx < MAX_KEYS) keystate[idx] = 1; // set 1 

	} else if (strncmp(buf, "ku", 2) == 0) {
		event->type = SDL_KEYUP;
		event->key.type = SDL_KEYUP;
		event->key.keysym.sym = idx;

		if (idx < MAX_KEYS) keystate[idx] = 0; // clean

	} else {
		return 0; 
	}

	return 1;
}

int SDL_PollEvent(SDL_Event *ev) {
	CallbackHelper();

	if (ev == NULL) return 0;
	return _sdl_fetch_event(ev);
}

int SDL_WaitEvent(SDL_Event *event) {
	if (event == NULL) return 0;

	while (_sdl_fetch_event(event) == 0) {
		CallbackHelper();
	}

	return 1;
}

int SDL_PeepEvents(SDL_Event *ev, int numevents, int action, uint32_t mask) {
	printf("%s no implement\n", __FUNCTION__);
	return 0;
}

uint8_t* SDL_GetKeyState(int *numkeys) {
	CallbackHelper();

	if (numkeys != NULL) {
		*numkeys = sizeof(keyname) / sizeof(char *);
	}
	return keystate;
}
