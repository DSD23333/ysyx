#include <klib.h>
#include <klib-macros.h>
#include <stddef.h>
#include <stdint.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

//NOTE: mem func start
void *memset(void *s, int c, size_t n) {
    unsigned char fill = (unsigned char)c;
    unsigned char *p = (unsigned char *)s;
    for(size_t i = 0; i < n; i++){
        *(p+i) = fill;
    }
    return s;
}

void *memcpy(void *dst, const void *src, size_t n) {
    unsigned char * p1 = (unsigned char *)dst;
    unsigned char * p2 = (unsigned char *)src;
    for(size_t i = 0; i < n; i++){
        *(p1+i) = *(p2+i);
    }
    return dst;
}

// 222111      --src
//    222111   --dst
//
//      222111 --src
// 222111      --dst
void *memmove(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;

    if (d > s && d < s + n) {
        for (size_t i = n-1; i >= 0; i--) {
            d[i] = s[i];
        }
    } else {
        for (size_t i = 0; i < n; i++) {
            d[i] = s[i];
        }
    }
    return dst;
}

static void *mempcpy(void *dst, const void *src, size_t n){
    return memcpy(dst, src, n) + n;
}

int memcmp(const void *s1, const void *s2, size_t n) {
    const unsigned char *p1 = (const unsigned char *)s1;
    const unsigned char *p2 = (const unsigned char *)s2;

    for (size_t i = 0; i < n; i++) {
        if (p1[i] != p2[i]) {
            return p1[i] - p2[i];
        }
    }
    return 0;
}
//NOTE: mem func end




//NOTE: str func start
size_t strlen(const char *s) {
    size_t count = 0;
    while (*s != '\0') {
        count ++;
        s ++;
    }
    return count;
}
static size_t strnlen(const char *s, size_t n) {
    size_t count = 0;
    for(size_t i = 0; i < n; i++){
        if(s[i] == '\0') {
            break;
        }
        else {
            count ++;
        }
    }
    return count;
}

static char *stpcpy(char *dst, const char *src) {
    char *p;
    p = mempcpy(dst, src, strlen(src));
    *p = '\0';
    return p;
}

static char *stpncpy(char *dst, const char *src, size_t dsize) {
    size_t dlen;
    dlen = strnlen(src, dsize);
    return memset(mempcpy(dst, src, dlen), 0, dsize - dlen);
}

char *strcpy(char *dst, const char *src) {
    stpcpy(dst,src);
    return dst;
}

char *strncpy(char *dst, const char *src, size_t dsize) {
    stpncpy(dst, src, dsize);
    return dst;
}

char *strcat(char *dst, const char *src) {
    stpcpy(dst + strlen(dst), src);
    return dst;
}

#define MIN(a, b) (a < b ? a : b)
int strcmp(const char *s1, const char *s2) {
    return memcmp(s1, s2, MIN(strlen(s1), strlen(s2)) + 1 );
}

int strncmp(const char *s1, const char *s2, size_t n) {
    return memcmp(s1, s2, MIN(MIN(strnlen(s1,n),strnlen(s2,n))+1, n));
}
//NOTE: str func end


#endif
