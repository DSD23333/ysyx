#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#include <errno.h>
#include <limits.h>

#define DELIM " , "
#define DELIM_LEN 3

//NOTE: gen by AI
int parse(const char *str, const char *format, ...)
{
    if (!str || !format) return -1;

    va_list args;
    va_start(args, format);

    int ret = 0;
    const char *p = str;

    for (const char *fmt = format; *fmt; fmt++) {
        if (*p == '\0') { ret = -1; goto done; }

        /* 寻找下一个 " , " 分割符 */
        const char *next_delim = strstr(p, DELIM);
        size_t tlen = next_delim ? (size_t)(next_delim - p) : strlen(p);

        switch (*fmt) {
            case 'd': { /* 十进制 int */
                int *out = va_arg(args, int *);
                if (!out || tlen == 0) { ret = -1; goto done; }

                char *endptr = NULL;
                errno = 0;
                long v = strtol(p, &endptr, 10);

                if (endptr != p + tlen || errno == ERANGE || v < INT_MIN || v > INT_MAX) {
                    ret = -1; goto done;
                }
                *out = (int)v;
                break;
            }
            case 'c': { /* 单字符 */
                char *out = va_arg(args, char *);
                if (!out || tlen != 1) { ret = -1; goto done; }
                *out = *p;
                break;
            }
            case 'x': { /* 16进制 uint32_t (必须 0x/0X 开头) */
                uint32_t *out = va_arg(args, uint32_t *);
                if (!out || tlen < 3 || p[0] != '0' || (p[1] != 'x' && p[1] != 'X')) {
                    ret = -1; goto done;
                }

                char *endptr = NULL;
                errno = 0;
                unsigned long v = strtoul(p, &endptr, 16);

                if (endptr != p + tlen || errno == ERANGE || v > UINT32_MAX) {
                    ret = -1; goto done;
                }
                *out = (uint32_t)v;
                break;
            }
            case 's': { /* 字符串：支持内部空格，严格以 " , " 分割 */
                char *out = va_arg(args, char *);
                size_t cap = va_arg(args, size_t);
                if (!out || cap == 0 || tlen >= cap) { ret = -1; goto done; }

                memcpy(out, p, tlen);
                out[tlen] = '\0';
                break;
            }
            default:
                ret = -1; goto done;
        }

        /* 移动指针：如果找到分隔符则跳过 DELIM_LEN，否则指向末尾 */
        p = next_delim ? next_delim + DELIM_LEN : p + tlen;
    }

    /* 格式串遍历完毕后，输入串必须刚好处理完（不能剩余多余字符） */
    if (*p != '\0') ret = -1;

done:
    va_end(args);
    if(ret == 1) printf("error in parsing\n");
    return ret;
}

