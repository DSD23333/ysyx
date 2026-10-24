#include <NDL.h>
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>



typedef void (*callback_func) (void *, uint8_t *, int);
callback_func audio_callback;
int audio_callback_ms;
int audio_callback_len = 0;
uint8_t *SDL_stream = NULL;
bool is_pause = 0;

void CallbackHelper(){
	static uint32_t base = 0;
	if(base == 0) base = SDL_GetTicks();

	if(SDL_GetTicks() - base > audio_callback_ms){
		base = SDL_GetTicks();
		if(is_pause == 0){
			audio_callback(NULL,SDL_stream,audio_callback_len);
			NDL_PlayAudio(SDL_stream, audio_callback_len);
		}
	}
}

// obtained is the hardware support format info in PA it is useless
int SDL_OpenAudio(SDL_AudioSpec *desired, SDL_AudioSpec *obtained) {
	NDL_OpenAudio(desired->freq, desired->channels, desired->samples);
	audio_callback    = desired->callback;
	audio_callback_ms = (desired->samples * 1000) / desired->freq;

	// NOTE: we need to div 8 to get the byte count, this is hardcode
	audio_callback_len= desired->samples * desired->channels * desired->format / 8;
	SDL_stream = (uint8_t *)malloc(audio_callback_len);
	return 0;
}

void SDL_CloseAudio() {
	// do nothing in PA??
}
// non-zero to pause, 0 to unpause.
void SDL_PauseAudio(int pause_on) {
	if(pause_on == 0){
		is_pause = 0;
	}
	else {
		is_pause = 1;
	}
}








void SDL_MixAudio(uint8_t *dst, uint8_t *src, uint32_t len, int volume) {
	printf("%s no implement\n", __FUNCTION__);
}

SDL_AudioSpec *SDL_LoadWAV(const char *file, SDL_AudioSpec *spec, uint8_t **audio_buf, uint32_t *audio_len) {
	printf("%s no implement\n", __FUNCTION__);
	return NULL;
}

void SDL_FreeWAV(uint8_t *audio_buf) {
	printf("%s no implement\n", __FUNCTION__);
}





void SDL_LockAudio() {
	printf("%s no implement\n", __FUNCTION__);
}

void SDL_UnlockAudio() {
	printf("%s no implement\n", __FUNCTION__);
}
