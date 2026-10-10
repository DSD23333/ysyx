#ifndef __CC_INFO_H__
#define __CC_INFO_H__

#include <common.h>
#include <stdbool.h>

typedef  struct{
	uint32_t inst;
	uint32_t PC;
	IFDEF(CONFIG_TRACE,char disasm[CONFIG_INSTBUF_SIZE]);
} info;
void update_cc_info(bool can_stdout);
void update_cpu_state();

extern info cc_info;

#endif
