#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

int printf(const char *fmt, ...) {
  panic("Not implemented");
}

int vsprintf(char *out, const char *fmt, va_list ap) {
  panic("Not implemented");
}

int sprintf(char *out, const char *fmt, ...) {
    int count = 0;

    va_list args;
    va_start(args, fmt);

    int idx_fmt = 0;
    int idx_out = 0;
    while (*(fmt+idx_fmt) != '\0') {
        if(*(fmt+idx_fmt) == '%'){
            idx_fmt += 1;
            switch (*(fmt + idx_fmt)) {
                case 'd':{
                    int num = va_arg(args, int);
                    int tmp = 1; // tmp is reversed num with a sentinel '1' in head which will be thrown later
                                 // e.g. num == 120, so the tmp == 1021
                    while(num / 10){
                        tmp = tmp * 10 + (num % 10);
                        num /= 10;
                    }
                    tmp = tmp * 10 + num;

                    // this loop will not write the sentinel '1' in
                    while(tmp / 10){
                        *(out + idx_out) = '0' + (tmp % 10);
                        count ++;
                        tmp /= 10;
                        idx_out += 1;
                    }

                    idx_fmt += 1; // move over the 'd'
                } break;
                case 's':{
                    char *str = va_arg(args, char *);
                    int len = strlen(str);
                    for(int i = 0; i < len; i++){
                        *(out+idx_out) = str[i]; // note: this didnt write \0
                        count ++;
                        idx_out ++;
                    }

                    idx_fmt += 1; // move over the 's'
                } break;

                default: panic("this format still in building\n");
            }
        }else {
            *(out + idx_out) = *(fmt + idx_fmt);
            count ++;
            idx_fmt++;
            idx_out++;
        }
    }
    *(out + idx_out) = '\0';
    count++;

    va_end(args);
    return count;
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  panic("Not implemented");
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  panic("Not implemented");
}

#endif
