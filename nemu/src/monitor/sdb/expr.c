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
#include <assert.h>
#include <isa.h>
#include <readline/readline.h>
#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/cdefs.h>

#define isop(x) ((tokens[x].type == TK_ADD)||\
                  (tokens[x].type== TK_SUB)||\
                  (tokens[x].type == TK_MUT)||\
                  (tokens[x].type == TK_DIV))

#define isop_a_s(x) ((tokens[x].type == TK_ADD)||\
                  (tokens[x].type== TK_SUB))

#define isop_m_d(x) ((tokens[x].type == TK_MUT)||\
                  (tokens[x].type == TK_DIV))

enum {
    TK_INIT, TK_NOTYPE, TK_ADD, TK_EQ,  TK_SUB,
    TK_MUT,  TK_DIV,    TK_HEX, TK_REG, TK_VAR,
    TK_L_PAREN, TK_R_PAREN, TK_POS_INT,TK_NEG_INT,
    TK_ERROR,TK_ORIGINAL_NEG,
};
static const char* type_table[] = {
  "INIT","NOTYPE", "ADD", "EQ",
  "SUB", "MUT", "DIV","HEX", "REG", "VAR",
  "L_PAREN", "R_PAREN",
  "POS_INT","NEG_INT",
  "ERROR","ORIGINAL_NEG",
};

typedef struct {
  const char *regex;
  int token_type;
} rule;

static rule rules[] = {
    {" +", TK_NOTYPE},
    
    {"\\$(\\$0|ra|sp|gp|tp|t[0-6]|s[0-9]|s1[01]|a[0-7])", TK_REG},
    
    {"0x[0-9a-fA-F]{1,8}", TK_HEX},

    // note: + at least one, * at least zero
    {"0[0-9a-zA-Z]+", TK_ERROR}, // 01 0a
    {"[0-9]+[a-zA-Z]+", TK_ERROR}, // 1a
                                   // TODO what if we introduce the right order of search main op?
                                   // does it need TK_NEG_INT
    {"[+*/\\-] *\\-[1-9]{1,}",TK_ORIGINAL_NEG}, // +-1 - -1
    {"[+*/\\-] *[+*/]+", TK_ERROR}, // - +
    {"\\( *[+*/\\-]+", TK_ERROR}, // (  // ( +
    {"\\- {2,}[1-9][0-9]*", TK_ERROR}, // -  22

    {"([1-9][0-9]*)", TK_POS_INT},
    {"\\- {0,1}[1-9][0-9]*", TK_NEG_INT},
    
    {"([a-zA-Z][0-9a-zA-Z_]*)", TK_VAR},
    
    {"==", TK_EQ},

    {"\\+", TK_ADD},
    {"\\-", TK_SUB},
    {"\\*", TK_MUT},
    {"\\/", TK_DIV},
    
    {"\\(", TK_L_PAREN},
    {"\\)", TK_R_PAREN},
};

// length of a array
#define NR_REGEX ARRLEN(rules)

// var in regex lib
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
#define TOKENNUM 32
typedef struct token {
  int type;
  char str[TOKENLEN];
  int value;
} Token;

static Token tokens[TOKENNUM] __attribute__((used)) = {};
static int idx_last_token = -1;
static int nr_token __attribute__((used))  = 0;

static void print_tokens(){
  int i;
  for(i = 0; i <= idx_last_token; i++){
    printf("%s:\t", type_table[tokens[i].type]);
    printf("%s\n", tokens[i].str);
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

// get token out form str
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
      // Try all rules one by one.
      // so the order in rules matters!!
    for (i = 0; i < NR_REGEX; i ++) {
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;
        Log("match rules[%d] = \"%s\" at position %d with len %d: %.*s",
            i, rules[i].regex, position, substr_len, substr_len, substr_start);

        if(rules[i].token_type == TK_ERROR){
          printf("error >_<!\n"); return 0;
        }
        else if (rules[i].token_type == TK_NOTYPE) {
          // do nothing with space 
        }
        else if (rules[i].token_type == TK_ORIGINAL_NEG) {
          if(substr_len >= TOKENLEN - 1 || j >= TOKENNUM -2){printf("token length out of range :(\n");return 0;}
          switch (e[position]) {
            case '*': tokens[j].type = TK_MUT;tokens[j].str[0]='*';idx_last_token++;j++;break;
            case '/': tokens[j].type = TK_DIV;tokens[j].str[0]='/';idx_last_token++;j++;break;
            case '-': tokens[j].type = TK_SUB;tokens[j].str[0]='+';idx_last_token++;j++;break;
            case '+': tokens[j].type = TK_ADD;tokens[j].str[0]='+';idx_last_token++;j++;break;
            default:printf("error in TK_ORIGINAL_NEG\n");assert(0);
          }

          tokens[j].type = TK_NEG_INT;
          tokens[j].str[0] = '-';
          int k; int z = 1;
          for(k = 1; k < substr_len; k++){
            if(e[position + k]!= '-' && e[position + k] != ' '){
              tokens[j].str[z] = e[position + k];
              z++;
            }
          }
          tokens[j].value = atoi(tokens[j].str);
          idx_last_token ++;
          j++;

        }
        else if (rules[i].token_type == TK_NEG_INT) {
          if(substr_len >= TOKENLEN - 1 || j >= TOKENNUM -2){printf("token length out of range :(\n");return 0;}
          tokens[j].type = TK_ADD;
          tokens[j].str[0] = '+';
          idx_last_token ++;
          j++;
          
          tokens[j].type = TK_NEG_INT;
          tokens[j].str[0] = '-';
          int k; int z = 1;
          for(k = 0; k < substr_len; k++){
            if(e[position + k]!= '-' && e[position + k] != ' '){
              tokens[j].str[z] = e[position + k];
              z++;
            }
          }
          // we change the abs str into neg value
          tokens[j].value = atoi(tokens[j].str);
          idx_last_token ++;
          j++;
        }
        else {
          if(substr_len >= TOKENLEN - 1){printf("token length out of range :(\n");return 0;}
          tokens[j].type = rules[i].token_type;
          for(int k = 0; k < substr_len; k++){
              tokens[j].str[k] = e[position + k];
          }

          if(rules[i].token_type == TK_POS_INT){
            tokens[j].value = atoi(tokens[j].str);
          }
          idx_last_token ++;
          j++;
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
    if (tokens[p].type != TK_L_PAREN || tokens[q].type != TK_R_PAREN) return 0;
    
    int balance = 0;
    for (int i = p + 1; i < q; i++) {
        if (tokens[i].type == TK_L_PAREN) balance++;
        else if (tokens[i].type == TK_R_PAREN) {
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
        if (tokens[i].type == TK_R_PAREN) balance++;
        else if (tokens[i].type == TK_L_PAREN) {
            balance--;
            if (balance < 0) return 1;
        }
    }
    return balance > 0;
}

// called when everything right
static int find_main_op(int p, int q){
  int idx;

  // if add or sub
  for(idx = q; idx >= p; idx--){ 
    if(isop(idx)){
      if(!isInParen(idx, p, q)){
        if(isop_a_s(idx)){
          return idx;
        }
      }
    }
  }

  // if there is no add or sub
  for(idx = q; idx >= p; idx--){ 
    if(isop(idx)){
      if(!isInParen(idx, p, q)){
        if(isop_m_d(idx)){
          return idx;
        }
      }
    }
  }

  printf("find_main_op error\n");
  assert(0);
  return -1;
}

static int eval(int p, int q) {
  if (p > q) {
    assert(0);
    return -1;
  }
  else if (p == q) {
    return tokens[p].value;
  }
  else if (check_parentheses(p, q)) {
    return eval(p + 1, q - 1);
  }
  else {
    int op = find_main_op(p, q);
    int val1 = eval(p, op - 1);
    int val2 = eval(op + 1, q);
    switch (tokens[op].type) {
      case TK_ADD: printf("%d + %d\n",val1, val2);return val1 + val2;
      case TK_SUB: printf("%d - %d\n",val1, val2);return val1 - val2;
      case TK_MUT: printf("%d * %d\n",val1, val2);return val1 * val2;
      case TK_DIV: printf("%d / %d\n",val1, val2);return val1 / val2;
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

    print_tokens();
    int res = eval(0,idx_last_token);
    printf("res = %d\n", res);
    return 0;
  }
}
