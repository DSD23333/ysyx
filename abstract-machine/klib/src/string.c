#include <klib.h>
#include <klib-macros.h>
#include <stddef.h>
#include <stdint.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

void *memset(void *s, int c, size_t n) {
    char block = (char) c;
    char *p = (char *)s;
    for(int i = 0; i < n; i++){
        *(p+i) = block;
    }
    return s;
}

void *memmove(void *dst, const void *src, size_t n) {
    return dst;
}

void *memcpy(void *out, const void *in, size_t n) {
    char * p1 = (char *)out;
    char * p2 = (char *)in;
    for(int i = 0; i < n; i++){
        *(p1+i) = *(p2+i);
    }

    return out;
}

void *mempcpy(void *out, const void *src, size_t n){
    out = memcpy(out, src, n);
    return out + n;
}

int memcmp(const void *s1, const void *s2, size_t n) {
    int res = 0;
    return res;
}
size_t strlen(const char *s) {
    size_t count = 0;
    while (*s != '\0') {
        count ++;
        s ++;
    }
    return count;
}

char *strpcpy(char *dst, const char *src) {
    char *p;
    p = mempcpy(dst, src, strlen(src));
    *p = '\0';
    return p;
}

char *strcpy(char *dst, const char *src) {
    strpcpy(dst,src);
    return dst;
}

char *strncpy(char *dst, const char *src, size_t n) {
    return dst;
}

char *strcat(char *dst, const char *src) {
    char *p = dst;
    while (*p != '\0') {
        p++;
    }
    while (*src != '\0') {
        *p = *src;
        p++;
        src++;
    }
    *p = '\0';
    return dst;
}

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        ++s1;
        ++s2;
    }
    return *s1 - *s2;
}

int strncmp(const char *s1, const char *s2, size_t n) {
    if(n==0){
        return 0;
    }
    while (--n && *s1 && (*s1 == *s2)) {
        ++s1;
        ++s2;
    }
    return *s1 - *s2;
}


#endif
