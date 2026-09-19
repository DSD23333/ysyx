#include <am.h>
#include <nemu.h>
#include <klib.h>

#define KEYDOWN_MASK 0x8000

void __am_input_keybrd(AM_INPUT_KEYBRD_T *kbd) {
    uint32_t code =  inl(KBD_ADDR);
    kbd->keydown = (code & KEYDOWN_MASK) >> 15;

    //NOTE: since the large code is 101 0010 we can do this truncating
    kbd->keycode = (uint32_t)(uint8_t)code;
}
