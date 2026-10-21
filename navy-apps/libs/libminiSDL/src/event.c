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
	printf("%s no implement", __FUNCTION__);
	return 0;
}

int SDL_PollEvent(SDL_Event *ev) {
	printf("%s no implement", __FUNCTION__);
	return 0;
}

int SDL_WaitEvent(SDL_Event *event) {

	char buf[24];
	if(NDL_PollEvent(buf, 24) == 1){
		char key[16];
		sscanf(buf, "%*s %s\n", key);

		int idx;
		for(idx= 0; idx < sizeof(keyname) / sizeof(char *); idx++){
			if(strcmp(key, keyname[idx]) == 0) break;
		}

		if(strncmp(buf, "kd", 2) == 0){
			event->type = SDL_KEYDOWN;
			event->key.type = SDL_KEYDOWN;
			event->key.keysym.sym = idx;
		}
		else {
			event->type = SDL_KEYUP;
			event->key.type = SDL_KEYUP;
			event->key.keysym.sym = idx;
		}
	}

	// if error ret 0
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
