#include <am.h>
#include <nemu.h>

#define SYNC_ADDR (VGACTL_ADDR + 4)

static int win_size_w;
static int win_size_h;
void __am_gpu_init() {
    // NOTE: when GPU is undef in nemu this casue read mem problem
    // int i;
    // uint32_t size_data = inl(VGACTL_ADDR);
    // win_size_w = (int32_t)(         size_data >> 16);
    // win_size_h = (int32_t)(uint16_t)size_data;
    //
    // uint32_t *fb = (uint32_t *)(uintptr_t)FB_ADDR;
    // for (i = 0; i < win_size_w * win_size_h; i ++) fb[i] = 0x00ff00ff;
    // outl(SYNC_ADDR, 1); // this write the other 32B reg in vgactr
}

void __am_gpu_config(AM_GPU_CONFIG_T *cfg) {
  *cfg = (AM_GPU_CONFIG_T) {
    .present = true, .has_accel = false,
    .width = win_size_w, .height = win_size_h,
    .vmemsz = 0
  };
}

// AM_DEVREG(11, GPU_FBDRAW,   WR, int x, y; void *pixels; int w, h; bool sync);
// x y is start point, w h is block size 
void __am_gpu_fbdraw(AM_GPU_FBDRAW_T *ctl) {

    if(ctl->pixels != NULL){
        uint32_t *pixels = ctl->pixels;
        int count = 0;
        for(int yi = ctl->y; yi < ctl->y + ctl->h; yi++){
            for(int xi = ctl->x; xi <ctl->x + ctl->w; xi++){
                outl(FB_ADDR + (yi * win_size_w + xi) * 4, pixels[count]); //NOTE: debug: * 4
                count ++;
            }
        }
    }
    if (ctl->sync) {
        outl(SYNC_ADDR, 1);
    }
}

void __am_gpu_status(AM_GPU_STATUS_T *status) {
  status->ready = true;
}
