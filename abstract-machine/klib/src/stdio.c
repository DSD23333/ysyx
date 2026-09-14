#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <limits.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)


int vsnprintf(char *out, size_t n, const char *fmt, va_list args) {
    int count = 0;

    int idx_fmt = 0;
    int idx_out = 0;
    while (*(fmt+idx_fmt) != '\0' && (n==-1 ? 1 : n)) {
        if(*(fmt+idx_fmt) == '%'){
            idx_fmt += 1;
            switch (*(fmt + idx_fmt)) {
                case 'c':{
                    char c = va_arg(args,int);
                    *(out + idx_out) = c;
                    count ++;
                    if(n!=-1){n--; if(n==0) break;}

                    idx_fmt++;
                    idx_out++;

                    break;
                }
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
                        if(n!=-1){n--; if(n==0) break;}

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
                        if(n!=-1){n--; if(n==0) break;}

                        idx_out ++;
                    }

                    idx_fmt += 1; // move over the 's'
                } break;

                default: panic("this format still in building\n");
            }
        }else {
            *(out + idx_out) = *(fmt + idx_fmt);
            count ++;
            if(n!=-1){n--; if(n==0) break;}

            idx_fmt++;
            idx_out++;
        }
    }
    
    if(n > 0){
        out[count] = '\0';
    }
    va_end(args);
    return count;
}

int vsprintf(char *out, const char *fmt, va_list args) {
    return vsnprintf(out, -1, fmt, args);
}

int sprintf(char *out, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    return vsprintf(out, fmt, args);
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    return vsnprintf(out, -1,fmt, args);
}

//FIXME: can i set a buf like this for printf?
#define BUF_SIZE 10000
int printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    char buf[BUF_SIZE];
    int count = vsnprintf(buf, BUF_SIZE, fmt, args);
    for(int i = 0; i < count; i++){
        putch(buf[i]);
    }
    return count;
}


#endif
