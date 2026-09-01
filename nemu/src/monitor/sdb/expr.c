/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include "debug.h"
#include "macro.h"
#include <assert.h>
#include <isa.h>
#include <readline/readline.h>
#include <regex.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/cdefs.h>
#include <memory/paddr.h>
#include <sys/types.h>

#define TYPE(idx) tokens[idx].type
#define isop(x) ((tokens[x].type == TK_ADD)||\
                  (tokens[x].type== TK_SUB)||\
                  (tokens[x].type == TK_MUT)||\
                  (tokens[x].type == TK_DIV)||\
                  (tokens[x].type == TK_EQ)||\
                  (tokens[x].type == TK_NEQ)||\
                  (tokens[x].type == TK_LOGIC_AND)||\
                  (tokens[x].type == TK_DEREF))

#define isop_a_s(x) ((tokens[x].type == TK_ADD)||\
                  (tokens[x].type== TK_SUB))

#define isop_m_d(x) ((tokens[x].type == TK_MUT)||\
                  (tokens[x].type == TK_DIV))

#define TYPE_MATCH rules[i].type
#define TYPE_STORE tokens[j].type
#define STR_MATCH_CHAR(idx) e[position + idx]
#define STR_STORE_CAHR(idx) tokens[j].str[idx]
#define STR_STORE tokens[j].str
#define VALUE_STORE tokens[j].value
#define IDX_UPDATE idx_last_token ++;j++
#define STORE_ALL_CAHR for(int k = 0; k < substr_len; k++){STR_STORE_CAHR(k) = STR_MATCH_CHAR(k);}



enum {
    TK_INIT, TK_NOTYPE,
    TK_ERROR,

    TK_ADD, TK_SUB, TK_MUT, TK_DIV, TK_EQ, TK_NEQ, TK_LOGIC_AND, TK_DEREF,
    TK_HEX, TK_REG, TK_VAR,
    TK_L, TK_R,
    TK_POS_INT, TK_SUB_A_NUM,TK_DOUBLE_NEG,
};
char *type_table[] = {
  "INIT", "NOTYPE",
  "ERROR",
  "ADD", "SUB", "MUT", "DIV", "EQ", "NEQ", "LOGIC_AND", "DREF",
  "HEX", "REG", "VAR",
  "L", "R",
  "POS_INT", "SUB_A_NUM", "DOUBLE_NEG",
};

typedef struct {
  const char *regex;
  int type;
} rule;

static rule rules[] = {
    // note: + at least one, * at least zero
    {" +", TK_NOTYPE},
    {"\n+", TK_NOTYPE}, // note there is \n in test set we gen
    
    {"\\$(\\$0|ra|sp|gp|tp|t[0-6]|s[0-9]|s1[01]|a[0-7]|pc)", TK_REG},
    
    {"ox[0-9a-fA-F]{1,8}", TK_ERROR},
    {"0x[0-9a-fA-F]{1,8}", TK_HEX},

    {"0u",TK_POS_INT}, // for convenient we sort 0u into "POS_INT"

    {"0[0-9a-tvA-Z]+", TK_ERROR}, // 01 0a
    {"[0-9]+[a-tv-zA-Z]+", TK_ERROR}, // 1a ignore char u

    {"\\+ *[+/\\-]+", TK_ERROR},
    {"\\- *[+/]+", TK_ERROR},
    {"\\* *[+/\\-]+", TK_ERROR},
    {"\\/ *[+/*\\-]+", TK_ERROR},

    {"\\- *\\- *[+*/\\-]+", TK_ERROR}, // --+
    {"\\( *[+/\\-]+", TK_ERROR}, // (+-/

    {"\\- *\\- *[1-9][0-9]*u",TK_DOUBLE_NEG}, // --23u only for const num
    {"\\- *\\- *0u",TK_DOUBLE_NEG}, // --0u

    {"\\- {0,}[1-9][0-9]*u", TK_SUB_A_NUM},
    {"[1-9][0-9]*u", TK_POS_INT},
    
    {"([a-zA-Z][0-9a-zA-Z_]*)", TK_VAR},
    
    {"==", TK_EQ},
    {"!=", TK_NEQ},
    {"&&", TK_LOGIC_AND},

    {"\\+", TK_ADD},
    {"\\-", TK_SUB},
    {"\\*", TK_MUT},
    {"\\/", TK_DIV},
    
    {"\\(", TK_L},
    {"\\)", TK_R},

    // if thre is a case I dont consider, it cast error at all.
    {".",TK_ERROR},
};

#define NR_REGEX ARRLEN(rules)

static regex_t re[NR_REGEX] = {};
void init_regex() {
  int i;
  char error_msg[128];
  int ret;

  for (i = 0; i < NR_REGEX; i ++) {
    ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}

#define TOKENLEN 32
#define TOKENNUM 536
typedef struct token {
  int type;
  char str[TOKENLEN];
  uint32_t value;
} Token;

static Token tokens[TOKENNUM] __attribute__((used)) = {};
static int idx_last_token = -1;
static int nr_token __attribute__((used))  = 0;

static void print_tokens() __attribute_used__;
static void print_tokens(){
  int i = 0;
  int j;
  while (tokens[i].type != TK_INIT) {
    j = 0;
    printf("%s\t\t",type_table[tokens[i].type]);
    while (tokens[i].str[j] != '\0') {
      printf("%c",tokens[i].str[j]);
      j++;
    }
    printf("\n");
    i ++;
  }
}

static void clean_tokens(){
  int i;
  int j;
  idx_last_token = -1;
  for(i = 0; i < TOKENNUM; i++){
    tokens[i].type = TK_INIT;
    for(j = 0; j < TOKENLEN; j++){
      tokens[i].str[j] = 0;
    }
  }
}

static bool make_token(char *e) {
  int position = 0;
  int j = 0; // tokens[j]
  int i; // rule in match
  regmatch_t pmatch;

  nr_token = 0;

  while (e[position] != '\0') {
    if(j == TOKENNUM){
      printf("too much tokens :(\n");
      return 0;
    }

    for (i = 0; i < NR_REGEX; i ++) {
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        int substr_len = pmatch.rm_eo;
        // char *substr_start = e + position;
        // Log("match rules[%d] = \"%s\" at position %d with len %d: %.*s",
        //     i, rules[i].regex, position, substr_len, substr_len, substr_start);

        if(TYPE_MATCH == TK_ERROR){
          printf("error >_<!\n"); return 0;
        }
        else if (TYPE_MATCH == TK_NOTYPE) {

        }
        else {

          if(substr_len >= TOKENLEN - 1 || j >= TOKENNUM -2){printf("token length out of range :(\n");return 0;}

          else if (TYPE_MATCH == TK_DOUBLE_NEG || TYPE_MATCH == TK_SUB_A_NUM) {
            if(TYPE_MATCH == TK_DOUBLE_NEG){
              TYPE_STORE = TK_ADD;STR_STORE_CAHR(0)='+';IDX_UPDATE;
            }
            else {
              TYPE_STORE = TK_SUB;STR_STORE_CAHR(0)='-';IDX_UPDATE;
            }

            TYPE_STORE = TK_POS_INT;
            int k; int z = 0;
            for(k = 1; k < substr_len; k++){
              if(STR_MATCH_CHAR(k) != '-' && STR_MATCH_CHAR(k) != ' '){
                STR_STORE_CAHR(z) = STR_MATCH_CHAR(k);
                z++;
              }
            }
            VALUE_STORE = (uint32_t)atoi(STR_STORE);
            IDX_UPDATE;
          }
          else if (TYPE_MATCH == TK_POS_INT) {
            TYPE_STORE = TYPE_MATCH; STORE_ALL_CAHR;
            VALUE_STORE  = (uint32_t)atoi(STR_STORE);
            IDX_UPDATE;
          }
          else if (TYPE_MATCH == TK_HEX) {
            TYPE_STORE = TYPE_MATCH; STORE_ALL_CAHR;
            char *error;
             VALUE_STORE = (uint32_t)strtoul(STR_STORE, &error, 16);
            if(*error != '\0'){printf("error when hex 2 num\n"); assert(0);}
            IDX_UPDATE;
          }
          else if (TYPE_MATCH == TK_REG) {
            TYPE_STORE = TYPE_MATCH; STORE_ALL_CAHR;
            bool success = 0;
            VALUE_STORE =  isa_reg_str2val((STR_STORE)+1, &success); // 1 is for '$' leader char in reg
            if(success == 0){printf("error in reg var getting\n"); assert(0);}
            IDX_UPDATE;
          }
          else if (TYPE_MATCH == TK_MUT) {
            STORE_ALL_CAHR;
            if(j == 0){TYPE_STORE = TK_DEREF;}
            else if (tokens[j-1].type == TK_L ||
                tokens[j-1].type == TK_ADD ||
                tokens[j-1].type == TK_SUB ||
                tokens[j-1].type == TK_DIV ||
                tokens[j-1].type == TK_MUT ||
                tokens[j-1].type == TK_DEREF)
            {
              TYPE_STORE = TK_DEREF;
            }
            else {
              TYPE_STORE = TK_MUT;
            }
            IDX_UPDATE;
          }
          else {
            TYPE_STORE = TYPE_MATCH; STORE_ALL_CAHR;
            IDX_UPDATE;
          }

        }

        position += substr_len;
        break;
      }
    }

    if (i == NR_REGEX) {
      printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
      return false;
    }
  }

  return true;
}

// ======================= handle tokens ===================
static int check_parentheses(int p, int q){
    if (tokens[p].type != TK_L || tokens[q].type != TK_R) return 0;
    
    int balance = 0;
    for (int i = p + 1; i < q; i++) {
        if (tokens[i].type == TK_L) balance++;
        else if (tokens[i].type == TK_R) {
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

static uint32_t eval(int p, int q, bool *success) __attribute_used__;
static uint32_t eval(int p, int q, bool *success) {
  if (p > q) {
    *success = 0;
    return -1;
  }
  else if (p == q) { 
    //TODO if token is a var
    return tokens[p].value;
  }
  else if (check_parentheses(p, q)) {
    return eval(p + 1, q - 1, success);
  }
  else {
    int op = find_main_op(p, q, success);if(*success == 0){return -1;}
    printf("%d\n",op);
    uint32_t val1 = 0;
    if(tokens[op].type != TK_DEREF){
      val1 = eval(p, op - 1, success);if(*success == 0){return -1;}
    }
    uint32_t val2 = eval(op + 1, q, success);if(*success == 0){return -1;}
    switch (tokens[op].type) {
      case TK_ADD: printf("%u + %u\n",val1, val2);return val1 + val2;
      case TK_SUB: printf("%u - %u\n",val1, val2);return val1 - val2;
      case TK_MUT: printf("%u * %u\n",val1, val2);return val1 * val2;
      case TK_DIV: printf("%u / %u\n",val1, val2);return val1 / val2;

      case TK_EQ:  printf("%u == %u\n",val1, val2);return (val1 == val2);
      case TK_NEQ: printf("%u != %u\n",val1, val2);return (val1 != val2);
      case TK_LOGIC_AND: printf("%u && %u\n",val1, val2);return ((val1 > 0) && (val2 > 0));
      case TK_DEREF:  printf("*%u\n",val2);return paddr_read(val2,4);
      default: {printf("oops >_<!\n"); assert(0);}
    }
  }
}

// the func exposed out =====================================
word_t expr(char *e, bool *success) {

  clean_tokens();
  if (!make_token(e)) {
    *success = false;
    return 0;
  }
  else {
    *success = true;
    // print_tokens();

    int res = eval(0,idx_last_token, success);
    if(*success == 0){
      printf("bad expr >_<!\n");
      return -1;
    }
    else {
      printf("res = %u\n", res);
      return res;
    }
  }
}
