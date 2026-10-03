#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <regex.h>

#include <macro.h>
#include <monitor/expr.h>

#define TYPE(idx) tokens[idx].type
#define isop(x) ((tokens[x].type == TK_ADD)||\
                  (tokens[x].type== TK_SUB)||\
                  (tokens[x].type == TK_MUT)||\
                  (tokens[x].type == TK_DIV)||\
                  (tokens[x].type == TK_EQ)||\
                  (tokens[x].type == TK_NEQ)||\
                  (tokens[x].type == TK_LOGIC_AND)||\
                  (tokens[x].type == TK_DEREF))

#define TOKENLEN 16
#define TOKENNUM 32
typedef struct token {
  int type;
  char str[TOKENLEN];
  uint32_t value;
} Token;
extern Token tokens[TOKENNUM];

//TODO: what is this
static int check_parentheses(int p, int q){
    if (tokens[p].type != TK_L || tokens[q].type != TK_R) return 0;
    
    int balance = 0;
    for (int i = p + 1; i < q; i++) {
        if (tokens[i].type == TK_L) balance++;
        if (tokens[i].type == TK_R) {
            balance--;
            if (balance < 0) return 0;
        }
    }
    return balance == 0;
}

// if the upper level paren is right
static int isInParen(int op, int p, int q){
    int balance = 0;
    for (int i = op - 1; i >= p; i--) {
        if (tokens[i].type == TK_R) balance++;
        else if (tokens[i].type == TK_L) {
            balance--;
            if (balance < 0) return 1;
        }
    }
    return balance > 0;
}

// called when everything right
static int find_main_op(int p, int q, bool *success){
  int idx;
  int count_l = 0;
  int count_r = 0;
// left side prior
find_l:
  for(idx = q; idx >= p; idx--){ 
    // TODO when adding a new op, remember to update the macro
    if(isop(idx)){
      if(!isInParen(idx, p, q)){
        switch (count_l) {
          case 0:if(TYPE(idx) == TK_LOGIC_AND){return idx;}else {break;}
          case 1:if(TYPE(idx) == TK_EQ || TYPE(idx) == TK_NEQ){return idx;}else {break;}
          case 2:if(TYPE(idx) == TK_ADD || TYPE(idx) == TK_SUB){return idx;}else {break;}
          case 3:if(TYPE(idx) == TK_MUT || TYPE(idx) == TK_DIV){return idx;}else {break;}
          default:;
        }
      }
    }
  }
  if(count_l<4){
    count_l ++;
    goto find_l;
  }
find_r:
  for(idx = p; idx <= q; idx++){ 
    // TODO when adding a new op, remember to update the macro
    if(isop(idx)){
      if(!isInParen(idx, p, q)){
        switch (count_r) {
          case 0:if(TYPE(idx) == TK_DEREF){return idx;}else {break;}
          default:;
        }
      }
    }
  }
  if(count_r<1){
    count_r ++;
    goto find_r;
  }

  *success = 0;
  return -1;
}

static uint32_t eval(int p, int q, bool *success) {
    static int count = 0;
    count ++;
    if (p > q) {
        *success = false;
        return -1;
    }
    else if (p == q) { 
        return tokens[p].value;
    }
    else if (check_parentheses(p, q)) {
        return eval(p + 1, q - 1, success);
    }
    else {
        int op = find_main_op(p, q, success);if(*success == 0){return -1;}
        uint32_t val1 = 0;
        if(tokens[op].type != TK_DEREF){
            val1 = eval(p, op - 1, success);if(*success == 0){return -1;}
        }
        uint32_t val2 = eval(op + 1, q, success);if(*success == 0){return -1;}
        switch (tokens[op].type) {
            case TK_ADD:              return val1 + val2;
            case TK_SUB:              return val1 - val2;
            case TK_MUT:              return val1 * val2;
            case TK_DIV:              return val1 / val2;

            case TK_EQ:               return (val1 == val2);
            case TK_NEQ:              return (val1 != val2);
            case TK_LOGIC_AND:        return ((val1 > 0) && (val2 > 0));
            // case TK_DEREF:            return paddr_read(val2, 4, NOT_INST_MEM_OP);
            default:                  {printf("oops >_<!\n"); assert(0);}
        }
    }
}


uint32_t expr(char *e, bool *success) {
    *success = true;
    if (!make_token(e)) {
        *success = false;
        return -1;
    }
    else {
        int st = 0;
        int ed = 0; while (tokens[ed].type != TK_INIT) {ed+=1;} ed--;

        int res = eval(st,ed, success);
        if(*success == false){printf("bad expr >_<!\n"); return -1;}
        return res;
    }
}

