#include <monitor/sdb/arg_handler.h>

int isNum(const char *str) {
    if (str == NULL) return 0;
    
    while (*str && isspace((unsigned char)*str)) {
        str++;
    }
    
    if (*str == '+' || *str == '-') {
        str++;
    }
    
    if (*str == '\0' || !isdigit((unsigned char)*str)) {
        return 0;
    }
    
    while (*str) {
        if (!isdigit((unsigned char)*str)) {
            return 0;
        }
        str++;
    }
    
    return 1;
}

char isSingleChar(const char *str){
    if(str == NULL) return 0;
    while (*str && isspace((unsigned char)*str)) {
        str++;
    }
    if (*(str + 1 )  != '\0') return 0;

    return *str;
}

int isHex(char *str){
    if(*str != '0'|| *(str + 1) != 'x'){
        printf("plz use 0xdeafbeef format >_<!\n");
        return 0;
    }
    str += 2;
    if(*str == ' ' || *str == '\0'){
        printf("error hex format after 0x\n");
        return 0;
    }

    int count = 0;
    char c;
    uint32_t res;
    while (*str != '\0') {
        c = *str;
        res = (uint32_t)strtoul(&c, NULL, 16);
        if(res == 0 && c != '0'){
            printf("num out of HEX appear\n");
            return 0;
        }
        str ++;
        count ++;
    }
    if(count > 8) {
        printf("num goes beyond 32b...\n");
        return 0;
    }
    else {
        return 1;
    }
}

uint32_t getHex(char *str){
    uint32_t res;
    res = (uint32_t)strtoul(str, NULL, 16);
    return res;
}

