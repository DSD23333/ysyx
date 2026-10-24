#include <NDL.h>
#include <sdl-timer.h>
#include <stdio.h>

SDL_TimerID SDL_AddTimer(uint32_t interval, SDL_NewTimerCallback callback, void *param) {
	printf("%s no implement\n", __FUNCTION__);
	return NULL;
}

int SDL_RemoveTimer(SDL_TimerID id) {
	printf("%s no implement\n", __FUNCTION__);
	return 1;
}

uint32_t SDL_GetTicks() {
	return NDL_GetTicks();
}

extern void CallbackHelper();
void SDL_Delay(uint32_t ms) {
	uint32_t base = SDL_GetTicks();
	while (SDL_GetTicks() - base < ms) {
		CallbackHelper();
	}		
}
