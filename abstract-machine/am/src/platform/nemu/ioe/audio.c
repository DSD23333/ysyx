#include <am.h>
#include <klib.h>
#include <nemu.h>

#define AUDIO_FREQ_ADDR        (AUDIO_ADDR + 0x00)
#define AUDIO_CHANNELS_ADDR    (AUDIO_ADDR + 0x04)
#define AUDIO_SAMPLES_ADDR     (AUDIO_ADDR + 0x08)
#define AUDIO_SBUF_SIZE_ADDR   (AUDIO_ADDR + 0x0c)
#define AUDIO_INIT_ADDR        (AUDIO_ADDR + 0x10)
#define AUDIO_COUNT_ADDR       (AUDIO_ADDR + 0x14)

static int sbuf_size = 0;

//NOTE: head is the empty byte that can write
// we maintain this var in AM side
static int sbuf_write_head = 0;

void __am_audio_init() {
}

void __am_audio_config(AM_AUDIO_CONFIG_T *cfg) {
  cfg->present = true;
  cfg->bufsize = sbuf_size;
}

void __am_audio_ctrl(AM_AUDIO_CTRL_T *ctrl) {
  sbuf_size = inl(AUDIO_SBUF_SIZE_ADDR);
  sbuf_write_head = 0;

  outl(AUDIO_FREQ_ADDR, ctrl->freq);
  outl(AUDIO_CHANNELS_ADDR, ctrl->channels);
  outl(AUDIO_SAMPLES_ADDR, ctrl->samples);
  outl(AUDIO_INIT_ADDR, 1);
}

void __am_audio_status(AM_AUDIO_STATUS_T *stat) {
  stat->count = inl(AUDIO_COUNT_ADDR);
}

void __am_audio_play(AM_AUDIO_PLAY_T *ctl) {
  int len = ctl->buf.end - ctl->buf.start;
  uint8_t *src = (uint8_t *)ctl->buf.start;

  while (sbuf_size - inl(AUDIO_COUNT_ADDR) < len);

  for (int i = 0; i < len; i++) {
    outb(AUDIO_SBUF_ADDR + sbuf_write_head, src[i]);
    sbuf_write_head = (sbuf_write_head + 1) % sbuf_size;
  }

  // NOTE: the count just need to add len in AM side.
  // and while writing, in NEMU side code, sdl can read and sub the count
  // but once our writing is done, we just add len.
  // NOTE: there are locks in NEMU side code
  outl(AUDIO_COUNT_ADDR, inl(AUDIO_COUNT_ADDR) + len);
}
