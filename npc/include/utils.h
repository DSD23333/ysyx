#ifndef UTILS_H
#define UTILS_H


/* ============ 颜色宏定义 ============ */
#define RESET       "\033[0m"

/* 前景色 */
#define BLACK       "\033[30m"
#define RED         "\033[31m"
#define GREEN       "\033[32m"
#define YELLOW      "\033[33m"
#define BLUE        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define WHITE       "\033[37m"

/* 高亮前景色 */
#define BRED        "\033[1;31m"
#define BGREEN      "\033[1;32m"
#define BYELLOW     "\033[1;33m"
#define BBLUE       "\033[1;34m"
#define BMAGENTA    "\033[1;35m"
#define BCYAN       "\033[1;36m"
#define BWHITE      "\033[1;37m"

/* 背景色 */
#define BG_RED      "\033[41m"
#define BG_GREEN    "\033[42m"
#define BG_YELLOW   "\033[43m"
#define BG_BLUE     "\033[44m"


#include <stdio.h>
extern FILE* log_fp;
#define log_write(...) IFDEF(CONFIG_TARGET_NATIVE_ELF, \
  do { \
    if (log_fp != NULL) { \
      fprintf(log_fp, __VA_ARGS__); \
      fflush(log_fp); \
    } \
  } while (0) \
)

#define _Log(...) \
  do { \
    printf(__VA_ARGS__); \
    log_write(__VA_ARGS__); \
  } while (0)

#define Log(format, ...) \
	do{ \
    	printf(BLUE "[%s] " format"\n" RESET, __func__, ## __VA_ARGS__); \
		IFDEF(CONFIG_LOG,log_write(   "[%s] " format "\n", __func__, ## __VA_ARGS__)); \
	}while(0) 

#define Assert(cond, format, ...) \
	do { \
		if (!(cond)) { \
    		printf(RED "[%s] " format"\n" RESET, __func__, ## __VA_ARGS__); \
			IFDEF(CONFIG_LOG,log_write(   "[%s] " format "\n", __func__, ## __VA_ARGS__)); \
		} \
	} while (0)

#define panic(format, ...) Assert(0, format, ## __VA_ARGS__)

#define TODO() panic("please implement me")

#endif
