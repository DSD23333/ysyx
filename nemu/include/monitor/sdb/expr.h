#ifndef __EXPR_H__
#define __EXPR_H__

#include <stdint.h>
#include <stdbool.h>
enum {
    TK_INIT = 0,TK_NOTYPE,TK_ERROR,

    TK_ADD, TK_SUB, TK_MUT, TK_DIV, TK_DEREF,
    TK_EQ, TK_NEQ, TK_LOGIC_AND,
    TK_HEX, TK_REG, TK_VAR, TK_UINT,
    TK_L, TK_R,
};
void init_regex();
void free_regex();
bool make_token(char *e);
uint32_t expr(char *e, bool *success);

#endif
