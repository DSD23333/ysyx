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
                case 'l':{
                    uint64_t num = va_arg(args, uint64_t);
                
                    char buf[20]; /* uint64_t 最多 20 位十进制 */
                    int len = 0;
                
                    do {
                        buf[len++] = '0' + (num % 10);
                        num /= 10;
                    } while (num);
                
                    while (len--) {
                        *(out + idx_out) = buf[len];
                        count++;
                        if(n!=-1){n--; if(n==0) break;}
                
                        idx_out++;
                    }
                
                    idx_fmt += 1; /* move over the 'd' */
                } break;
                case 'd':{
                    int num = va_arg(args, int);
                    unsigned int unum;
                    int negative = 0;
                
                    if (num < 0) {
                        negative = 1;
                        unum = (unsigned int)(-(num + 1)) + 1u; /* 避免 -INT_MIN 溢出 */
                    } else {
                        unum = (unsigned int)num;
                    }
                
                    char buf[12]; /* int 最多 10 位数字，留足够空间 */
                    int len = 0;
                
                    do {
                        buf[len++] = '0' + (unum % 10);
                        unum /= 10;
                    } while (unum);
                
                    if (negative) {
                        *(out + idx_out) = '-';
                        count++;
                        if(n!=-1){n--; if(n==0) break;}
                        idx_out++;
                    }
                
                    while (len--) {
                        *(out + idx_out) = buf[len];
                        count++;
                        if(n!=-1){n--; if(n==0) break;}
                
                        idx_out++;
                    }
                
                    idx_fmt += 1; /* move over the 'd' */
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
