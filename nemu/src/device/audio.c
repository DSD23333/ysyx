// NOTE: this C code module is debug by gemini, i fail to debug with sdl
// NOTE: this C code module is debug by gemini, i fail to debug with sdl
// NOTE: this C code module is debug by gemini, i fail to debug with sdl
#include <common.h>
#include <device/map.h>
#include <SDL2/SDL.h>


enum {
	reg_freq,
	reg_channels,
	reg_samples,
	reg_sbuf_size,
	reg_init,
	reg_count,
	nr_reg
};

static uint8_t *sbuf = NULL;
static uint32_t *audio_base = NULL;

static uint32_t sbuf_read_ptr = 0;
static uint32_t count = 0;

// NOTE: this will be call in sdl-sub thread.
static void sdl_callback(void *userdata, uint8_t *stream, int len) {

	int bytes_to_read = (len < count) ? len : count;
	int bytes_first_part = CONFIG_SB_SIZE - sbuf_read_ptr;

	if (bytes_to_read <= bytes_first_part) {

		memcpy(stream, sbuf + sbuf_read_ptr, bytes_to_read);
		sbuf_read_ptr = (sbuf_read_ptr + bytes_to_read) % CONFIG_SB_SIZE;
	} else {

		memcpy(stream, sbuf + sbuf_read_ptr, bytes_first_part);
		memcpy(stream + bytes_first_part, sbuf, bytes_to_read - bytes_first_part);
		sbuf_read_ptr = bytes_to_read - bytes_first_part;
	}

	count -= bytes_to_read;
	audio_base[reg_count] = count;

	//NOTE: set the rest of data as silence when src is less than needing
	if (bytes_to_read < len) {
		memset(stream + bytes_to_read, 0, len - bytes_to_read);
	}

}

static void init_sdl_audio() {
	// NOTE: if there is a audio sub system before close it, then open a new one
	SDL_CloseAudio();
	count = 0;
	sbuf_read_ptr = 0;

	// open a new one
	SDL_AudioSpec s = {};
	s.format = AUDIO_S16SYS;
	s.userdata = NULL;
	s.freq = audio_base[reg_freq];
	s.channels = audio_base[reg_channels];
	s.samples = audio_base[reg_samples];
	s.callback = sdl_callback;

	if (SDL_InitSubSystem(SDL_INIT_AUDIO) == 0) {
		SDL_OpenAudio(&s, NULL);
		SDL_PauseAudio(0);
	}
}

// NOTE: this will be call in main thread.
// when shared var in need, it will lock the sdl call back func
static void audio_io_handler(uint32_t offset, int len, bool is_write) {
	int reg = offset / 4;
	if (is_write) {
		switch (reg) {
			case reg_init:
				init_sdl_audio();
				break;
			case reg_count:
				SDL_LockAudio();
				count = audio_base[reg_count];
				SDL_UnlockAudio();
				break;
		}
	} else {
		if (reg == reg_count) {
			SDL_LockAudio();
			audio_base[reg_count] = count;
			SDL_UnlockAudio();
		}
	}
}

void init_audio() {
	uint32_t space_size = sizeof(uint32_t) * nr_reg;
	audio_base = (uint32_t *)new_space(space_size);
	audio_base[reg_sbuf_size] = CONFIG_SB_SIZE;
	audio_base[reg_count] = 0;

	add_mmio_map("audio", CONFIG_AUDIO_CTL_MMIO, audio_base, space_size, audio_io_handler);

	sbuf = (uint8_t *)new_space(CONFIG_SB_SIZE);
	add_mmio_map("audio-sbuf", CONFIG_SB_ADDR, sbuf, CONFIG_SB_SIZE, NULL);
}
