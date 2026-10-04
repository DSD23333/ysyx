#ifndef __MACRO_H__
#define __MACRO_H__

#include <color.h>
#define ARRLEN(arr) (int)(sizeof(arr) / sizeof(arr[0]))

// NOTE: this only support one func
#define IFDEF(macro, ...) { \
    if(macro){ \
        __VA_ARGS__; \
    } \
}

#define Assert(cond, format, ...) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, format "\n", ##  __VA_ARGS__); \
            assert(cond); \
        } \
    } while (0)

#define log_write(...) \
do { \
	extern FILE* log_fp; \
	if (log_fp != NULL) { \
    	fprintf(log_fp, __VA_ARGS__); \
    	fflush(log_fp); \
	} \
} while (0)

#define Log(format, ...) \
do { \
	printf(BLUE"[%s]:" format "\n" RESET,  __func__, ## __VA_ARGS__); \
	log_write( "[%s]:" format "\n"      ,  __func__, ## __VA_ARGS__); \
} while (0)


#endif
