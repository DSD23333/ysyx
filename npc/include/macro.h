#ifndef __MACRO_H__
#define __MACRO_H__

#define ARRLEN(arr) (int)(sizeof(arr) / sizeof(arr[0]))

// NOTE: this only support one func
// if u want to call more func use orginal #if define #endif
#define IFDEF(macro, ...) { \
    if(macro){ \
        __VA_ARGS__; \
    } \
}



#endif
