#ifndef __MONITOR_SDB_ARG_HANDLER_H__
#define __MONITOR_SDB_ARG_HANDLER_H__

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <ctype.h>

int isNum(const char *str);
char isSingleChar(const char *str);
int isHex(char *str);
uint32_t getHex(char *str);

#endif
