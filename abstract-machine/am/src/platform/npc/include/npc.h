#ifndef NPC_H
#define NPC_H

#include ISA_H


#define MMIO_BASE 0xa0000000

#define SERIAL_PORT     0x10000000
#define RTC_ADDR        0xa0000048

#define KBD_ADDR        (MMIO_BASE + 0x0000060)
#define VGACTL_ADDR     (MMIO_BASE + 0x0000100)
#define AUDIO_ADDR      (MMIO_BASE + 0x0000200)
#define DISK_ADDR       (MMIO_BASE + 0x0000300)
#define FB_ADDR         (MMIO_BASE + 0x1000000)
#define AUDIO_SBUF_ADDR (MMIO_BASE + 0x1200000)


#endif
