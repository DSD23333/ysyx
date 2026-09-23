#include <am.h>
#include <klib.h>
#include <nemu.h>

#define AUDIO_FREQ_ADDR               (AUDIO_ADDR + 0x00)
#define AUDIO_CHANNELS_ADDR           (AUDIO_ADDR + 0x04)
#define AUDIO_SAMPLES_ADDR            (AUDIO_ADDR + 0x08)
#define AUDIO_SBUF_SIZE_ADDR          (AUDIO_ADDR + 0x0c)
#define AUDIO_INIT_ADDR               (AUDIO_ADDR + 0x10)
#define AUDIO_CAN_WRITE_COUNT_ADDR    (AUDIO_ADDR + 0x14)
#define AUDIO_CAN_READ_COUNT_ADDR     (AUDIO_ADDR + 0x18)
#define AUDIO_DATA_END_ADDR         (AUDIO_ADDR + 0x1c)

static bool is_init = 0;
static int sbuf_size = 0;
void __am_audio_init() {
    is_init = 1;
    sbuf_size = inl(AUDIO_SBUF_SIZE_ADDR);
}

void __am_audio_config(AM_AUDIO_CONFIG_T *cfg) {
    if(is_init){
        cfg->present = true;
        cfg->bufsize = inl(AUDIO_SBUF_SIZE_ADDR);
    }
    else {
        cfg->present = false;
        cfg->bufsize = -1;
    }
}

void __am_audio_ctrl(AM_AUDIO_CTRL_T *ctrl) {
        outl(AUDIO_FREQ_ADDR    , ctrl->freq);
        outl(AUDIO_CHANNELS_ADDR, ctrl->channels);
        outl(AUDIO_SAMPLES_ADDR , ctrl->samples);
    if(is_init){
        outl(AUDIO_INIT_ADDR, 1);
    }
}

void __am_audio_status(AM_AUDIO_STATUS_T *stat) {
    stat->count = inl(AUDIO_CAN_READ_COUNT_ADDR);
}

void __am_audio_play(AM_AUDIO_PLAY_T *ctl) {

    int len = ctl->buf.end - ctl->buf.start; //NOTE: end is the first byte in next turn.

    uint8_t *data = ctl->buf.start;
    uint32_t data_ed;

    while (inl(AUDIO_CAN_WRITE_COUNT_ADDR) < len){};
    for(int i = 0; i < len; i++){
        data_ed = inl(AUDIO_DATA_END_ADDR);
        if(data_ed == sbuf_size - 1){
            outb(AUDIO_SBUF_ADDR + (0), data[i]);
        }
        else {
            outb(AUDIO_SBUF_ADDR + (data_ed + 1), data[i]);
        }
    }

}
