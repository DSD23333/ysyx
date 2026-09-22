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
#define AUDIO_WRITE_HEAD_ADDR         (AUDIO_ADDR + 0x1c)

static bool is_init = 0;
void __am_audio_init() {
    is_init = 1;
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
    uint32_t write_head = inl(AUDIO_WRITE_HEAD_ADDR);
    uint32_t sbuf_size  = inl(AUDIO_SBUF_SIZE_ADDR);

    printf("can write before write %d\n",inl(AUDIO_CAN_WRITE_COUNT_ADDR));

    while (inl(AUDIO_CAN_WRITE_COUNT_ADDR) < len){};
    for(int i = 0; i < len; i++){
        if(write_head == sbuf_size) write_head = 0;
        outb(AUDIO_SBUF_ADDR + write_head, data[i]);
        write_head ++;
    }

    outl(AUDIO_WRITE_HEAD_ADDR, write_head);

    int count = inl(AUDIO_CAN_WRITE_COUNT_ADDR);
    outl(AUDIO_CAN_WRITE_COUNT_ADDR, count - len);

    printf("can write after %d\n",inl(AUDIO_CAN_WRITE_COUNT_ADDR));
}
