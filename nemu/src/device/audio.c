/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include <fcntl.h>
#include <unistd.h>

#include <common.h>
#include <device/map.h>
#include <SDL2/SDL.h>

enum {
  reg_freq,
  reg_channels,
  reg_samples,
  reg_sbuf_size,
  reg_init,
  reg_can_write_count,
  reg_can_read_count,
  reg_data_ed,
  nr_reg
};

static uint8_t *sbuf = NULL;
static uint32_t *audio_base = NULL;
static int32_t freq     = 0;
static int32_t channels = 0;
static int32_t samples  = 0;

static int32_t data_ed = 0;
static int32_t data_st  = 0; // sbuf[read_head] will be the first byte which is read next callback turn
static int32_t can_write_count = CONFIG_SB_SIZE;
static int32_t can_read_count  = 0;

static void update_data_ed(uint32_t offset, int len, bool is_write){
    if(is_write){
        if(data_ed == CONFIG_SB_SIZE - 1){
            data_ed = 0;
        }
        else {
            data_ed ++;
        }

        can_write_count --;
        can_read_count ++;
    }
}

static void update_count_when_read(){
    if(data_st == data_ed){
        can_write_count = CONFIG_SB_SIZE - 1;
        can_read_count  = 1;
    }
    if(data_st >  data_ed){
        can_write_count = data_st - data_ed - 1;
        can_read_count  = CONFIG_SB_SIZE - can_write_count;
    }
    if(data_st <  data_ed){
        can_read_count  = data_ed - data_st + 1;
        can_write_count = CONFIG_SB_SIZE - can_read_count;
    }

    audio_base[reg_can_write_count] = can_write_count;
    audio_base[reg_can_read_count] = can_read_count;

}

static size_t sbuf_read(unsigned char* dest, size_t len){

    size_t bytes_to_read = (len < can_read_count) ? len : can_read_count;//NOTE: this if statement is got from AI
    size_t bytes_after_read_ptr = CONFIG_SB_SIZE - data_st;

    if (bytes_to_read <= bytes_after_read_ptr) {
        //NOTE: do not need to turn to ring buf head.
        memcpy(dest, sbuf + data_st, bytes_to_read);
        data_st = (data_st + bytes_to_read) % CONFIG_SB_SIZE;
    } else {
        //NOTE: need to turn to ring buf head.
        memcpy(dest, sbuf + data_st, bytes_after_read_ptr);
        memcpy(dest + bytes_after_read_ptr, sbuf, bytes_to_read - bytes_after_read_ptr);
        data_st = bytes_to_read - bytes_after_read_ptr;
    }

    can_read_count -= bytes_to_read;

    return bytes_to_read;
}
static void sdl_callback(void *userdata, uint8_t *stream, int len) {
    unsigned char *dest = stream;
    size_t bytes_read = sbuf_read(dest, len);
    if(bytes_read < len){
        memset(stream + bytes_read, 0, len - bytes_read);
    }
}

static void init_sdl_audio(){
  SDL_AudioSpec s = {};
  s.format = AUDIO_S16SYS;
  s.userdata = NULL;
  s.freq = freq;
  s.channels = channels;
  s.samples = samples;
  s.callback = sdl_callback;

  can_write_count = 0;
  int ret = SDL_InitSubSystem(SDL_INIT_AUDIO);
  if (ret == 0) {
    SDL_OpenAudio(&s, NULL);
    SDL_PauseAudio(0);
  }
}

static void audio_io_handler(uint32_t offset, int len, bool is_write) {
    if(is_write){
        switch (offset / 4) {
            case reg_freq:            freq            = audio_base[reg_freq];     break;
            case reg_channels:        channels        = audio_base[reg_channels]; break;
            case reg_samples:         samples         = audio_base[reg_samples];  break;
            case reg_can_write_count: can_write_count = audio_base[reg_can_write_count]; update_count_when_read(); break;
            case reg_init:            init_sdl_audio();                    break;
            default: printf("default in write now offset / 4 = %d\n", offset / 4);
        }
    }
    else {
        switch (offset / 4) {
            case reg_sbuf_size:  audio_base[reg_sbuf_size]  = CONFIG_SB_SIZE; break;
            case reg_data_ed:   audio_base[reg_data_ed] = data_ed; break;
            case reg_can_write_count: update_count_when_read(); break;
            case reg_can_read_count:  update_count_when_read(); break;
            default: printf("default in read now offset / 4 = %d\n", offset /4);
        }
    }
}

void init_audio() {

    uint32_t space_size = sizeof(uint32_t) * nr_reg;
    audio_base = (uint32_t *)new_space(space_size);
    audio_base[reg_sbuf_size]            = CONFIG_SB_SIZE;
    audio_base[reg_can_write_count]      = CONFIG_SB_SIZE;
    audio_base[reg_can_read_count]       = 0;
    audio_base[reg_data_ed]           = 0;

#ifdef CONFIG_HAS_PORT_IO
    add_pio_map ("audio", CONFIG_AUDIO_CTL_PORT, audio_base, space_size, audio_io_handler);
#else
    add_mmio_map("audio", CONFIG_AUDIO_CTL_MMIO, audio_base, space_size, audio_io_handler);
#endif

    sbuf = (uint8_t *)new_space(CONFIG_SB_SIZE);
    add_mmio_map("audio-sbuf", CONFIG_SB_ADDR, sbuf, CONFIG_SB_SIZE, update_data_ed);
}
