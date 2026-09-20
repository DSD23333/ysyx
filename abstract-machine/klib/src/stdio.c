#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <limits.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

#define UPDATE_SIZE() \
    do { \
        size--; \
        if (size == 1) { \
            goto done; \
        } \
    } while(0)

static int write_uint(char *buf, uint64_t val, int base, bool uppercase) {
    const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    int len = 0;
    if (val == 0) {
        buf[len++] = '0';
    } else {
        while (val > 0) {
            buf[len++] = digits[val % base];
            val /= base;
        }
    }
    return len;
}

int vsnprintf(char *out, size_t size, const char *fmt, va_list args) {
    if (!out || size == 0) return 0;

    size_t count = 0;
    size_t fmt_idx = 0;

    while (fmt[fmt_idx] != '\0') {
        if (fmt[fmt_idx] != '%') {
            out[count++] = fmt[fmt_idx++];
            UPDATE_SIZE();
            continue;
        }

        // 遇到了 '%'
        fmt_idx++; // 跳过 '%'

        switch (fmt[fmt_idx]) {
            case 's': {
                fmt_idx++;
                const char *str = va_arg(args, const char *);
                if (!str) str = "(null)";
                while (*str != '\0') {
                    out[count++] = *str++;
                    UPDATE_SIZE();
                }
                break;
            }

            case '%': {
                fmt_idx++;
                out[count++] = '%';
                UPDATE_SIZE();
                break;
            }

            case 'c': {
                fmt_idx++;
                out[count++] = (char)va_arg(args, int);
                UPDATE_SIZE();
                break;
            }

            case 'p': {
                fmt_idx++;
                uintptr_t val = (uintptr_t)va_arg(args, void *);
                // 输出前缀 "0x"
                out[count++] = '0'; UPDATE_SIZE();
                out[count++] = 'x'; UPDATE_SIZE();
                
                char buf[16];
                int len = write_uint(buf, val, 16, false);
                // 指针按 sizeof(void*)*2 补全前导零
                int pad = (sizeof(void *) * 2) - len;
                while (pad-- > 0) { out[count++] = '0'; UPDATE_SIZE(); }
                while (len-- > 0) { out[count++] = buf[len]; UPDATE_SIZE(); }
                break;
            }

            case '0': {
                fmt_idx++; // 跳过 '0'
                int width = fmt[fmt_idx++] - '0'; // 获取 2 或 4
                char type = fmt[fmt_idx++];       // 获取 x, X, d

                char buf[32];
                int len = 0;
                bool is_neg = false;

                if (type == 'd') {
                    int val = va_arg(args, int);
                    if (val < 0) { is_neg = true; val = -val; }
                    len = write_uint(buf, val, 10, false);
                } else {
                    unsigned int val = va_arg(args, unsigned int);
                    len = write_uint(buf, val, 16, (type == 'X'));
                }

                if (is_neg) {
                    out[count++] = '-';
                    UPDATE_SIZE();
                    width--; // 负号占用一位宽度
                }

                while (width > len) {
                    out[count++] = '0';
                    UPDATE_SIZE();
                    width--;
                }
                while (len-- > 0) {
                    out[count++] = buf[len];
                    UPDATE_SIZE();
                }
                break;
            }

            case 'l': {
                fmt_idx++; // 跳过第一个 'l'
                bool is_ll = false;
                if (fmt[fmt_idx] == 'l') {
                    is_ll = true;
                    fmt_idx++; // 跳过第二个 'l'
                }
                
                // 此时 fmt[fmt_idx] 应为 'd'
                if (fmt[fmt_idx] == 'd') fmt_idx++;

                int64_t val = is_ll ? va_arg(args, long long) : va_arg(args, long);
                char buf[32];
                if (val < 0) {
                    out[count++] = '-';
                    UPDATE_SIZE();
                    val = -val;
                }
                int len = write_uint(buf, val, 10, false);
                while (len-- > 0) {
                    out[count++] = buf[len];
                    UPDATE_SIZE();
                }
                break;
            }

            case 'd': {
                fmt_idx++;
                int val = va_arg(args, int);
                char buf[32];
                if (val < 0) {
                    out[count++] = '-';
                    UPDATE_SIZE();
                    val = -val;
                }
                int len = write_uint(buf, val, 10, false);
                while (len-- > 0) {
                    out[count++] = buf[len];
                    UPDATE_SIZE();
                }
                break;
            }

            case 'x': {
                fmt_idx++;
                unsigned int val = va_arg(args, unsigned int);
                char buf[32];
                int len = write_uint(buf, val, 16, false);
                while (len-- > 0) {
                    out[count++] = buf[len];
                    UPDATE_SIZE();
                }
                break;
            }

            default: {
                out[count++] = '%';
                UPDATE_SIZE();
                break;
            }
        }
    }

done:
    out[count] = '\0';
    return count;
}


int vsprintf(char *out, const char *fmt, va_list args) {
    return vsnprintf(out, SIZE_MAX, fmt, args);
}

int sprintf(char *out, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    return vsprintf(out, fmt, args);
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    return vsnprintf(out, SIZE_MAX, fmt, args);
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
