#include <NDL.h>
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include <wave.h>



typedef void (*callback_func) (void *, uint8_t *, int);
callback_func audio_callback = NULL;
int audio_callback_ms;
int audio_callback_len = 0;
uint8_t *SDL_stream = NULL;
bool is_pause = 0;

void CallbackHelper(){
	if(audio_callback == NULL) return;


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









SDL_AudioSpec *SDL_LoadWAV(const char *file, SDL_AudioSpec *spec, uint8_t **audio_buf, uint32_t *audio_len) {

	FILE *fp = fopen(file, "r");
	if(fp == NULL) {
		printf("file open error in %s\n", __FUNCTION__);
		assert(0);
	}

	Wav wav;
    RIFF_t riff;
    FMT_t fmt;
    Data_t data;

	fread(&wav, 1, sizeof(wav), fp);

    riff = wav.riff;
    fmt  = wav.fmt;
    data = wav.data;

	spec->freq     = fmt.SampleRate;
	spec->channels = fmt.NumChannels;
	spec->samples  = 4096; // default?? 

	if(fmt.BitsPerSample == 8){
		spec->format = AUDIO_U8;
	}
	else if(fmt.BitsPerSample == 16){
		spec->format = AUDIO_S16;
	}
	else {
		printf("wav fmt parsing error\n");
		assert(0);
	}
	
	*audio_len = data.Subchunk2Size;
	uint8_t *wave = malloc(data.Subchunk2Size);
	*audio_buf = wave;


	size_t file_size = 0;
	fseek(fp, 0, SEEK_END);
	file_size = ftell(fp);
	fseek(fp, 0 + file_size - data.Subchunk2Size, SEEK_SET);
	fread(wave, data.Subchunk2Size, 1, fp);

	fclose(fp);
	return spec;
}

void SDL_FreeWAV(uint8_t *audio_buf) {
	free(audio_buf);
}

// volume is for src FIXME: the volume overflow
void SDL_MixAudio(uint8_t *dst, uint8_t *src, uint32_t len, int volume) {
	for(int i = 0; i < len; i++){
		dst[i] += src[i] * volume / SDL_MIX_MAXVOLUME;
	}
}




void SDL_LockAudio() {
	printf("%s no implement\n", __FUNCTION__);
}

void SDL_UnlockAudio() {
	printf("%s no implement\n", __FUNCTION__);
}
