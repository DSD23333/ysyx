#ifndef DEVICE_H
#define DEVICE_H

#include <stdint.h>

#define SERIAL_PORT     0x10000000
// #define KBD_ADDR        
#define RTC_ADDR        0xa0000048
// #define VGACTL_ADDR     
// #define AUDIO_ADDR      
// #define DISK_ADDR       
// #define FB_ADDR         
// #define AUDIO_SBUF_ADDR 

uint32_t get_time(int idx);

#endif
