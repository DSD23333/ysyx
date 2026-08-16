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
#include <isa.h>

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <regex.h>
#include <stdio.h>

enum {
    TK_INIT, TK_NOTYPE, TK_ADD, TK_EQ, TK_SUB,
    TK_MUT, TK_DIV,
    TK_HEX, TK_REG, TK_VAR,
    TK_L_PAREN, TK_R_PAREN,
    TK_DEC_INT,
};
static const char* type_table[] = {
  "TK_INIT","TK_NOTYPE", "ADD", "EQ",
  "SUB", "MUT", "DIV",
  "HEX", "REG", "VAR",
  "L_PAREN", "R_PAREN",
  "DEC_INT"
};

typedef struct {
  const char *regex;
  int token_type;
} rule;

static rule rules[] = {
    {" +", TK_NOTYPE},
    
    {"\\$(\\$0|ra|sp|gp|tp|t[0-6]|s[0-9]|s1[01]|a[0-7])", TK_REG},
    
    {"0x[0-9a-fA-F]{1,8}", TK_HEX},

    {"0[0-9a-zA-Z]+", TK_NOTYPE},
    {"[0-9]+[a-zA-Z0-9]+", TK_NOTYPE},
    
    {"([1-9][0-9]*)", TK_DEC_INT},
    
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

/* Rules are used for many times.
 * Therefore we compile them only once before any usage.
 */
void init_regex() {
  int i;
  char error_msg[128];
  int ret;

  for (i = 0; i < NR_REGEX; i ++) {
    ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      // if the expr is invaild it assert
      panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}

#define TOKENLEN 32
#define TOKENNUM 32
typedef struct token {
  int type;
  char str[TOKENLEN]; //TODO what if this container too small??
} Token;

static Token tokens[TOKENNUM] __attribute__((used)) = {}; //TODO what if too small
static int nr_token __attribute__((used))  = 0;

static void print_tokens(){
  int i;
  for(i = 0; i < TOKENNUM; i++){
    if(tokens[i].type == 0){
      break;
    }
    printf("%s:\t", type_table[tokens[i].type]);
    printf("%s\n", tokens[i].str);
  }
}

static void clean_tokens(){
  int i;
  int j;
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
        /* Try all rules one by one. */
      // so the order in rules matters!!

    for (i = 0; i < NR_REGEX; i ++) {
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;

        Log("match rules[%d] = \"%s\" at position %d with len %d: %.*s",
            i, rules[i].regex, position, substr_len, substr_len, substr_start);

        /* TODO: Now a new token is recognized with rules[i]. Add codes
         * to record the token in the array `tokens'. For certain types
         * of tokens, some extra actions should be performed.
         */

        switch (rules[i].token_type) {
            case TK_ADD:
            case TK_EQ: 
            case TK_SUB:
            case TK_MUT: 
            case TK_DIV: 
            case TK_HEX: 
            case TK_REG: 
            case TK_VAR: 
            case TK_L_PAREN: 
            case TK_R_PAREN: 
            case TK_DEC_INT: 
                          {
                            if(substr_len >= TOKENLEN - 1){
                              printf("token length out of range :(\n");
                              return 0;
                            }
                              tokens[j].type = rules[i].token_type;
                              for(int k = 0; k < substr_len; k++){
                                  tokens[j].str[k] = e[position + k];
                              }
                              j++;
                              break;
                          }

          default: ; // TODO do nothing for useless token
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


// the func exposed out
word_t expr(char *e, bool *success) {
  clean_tokens();

  if (!make_token(e)) {
    *success = false;
    return 0;
  }
  *success = true;

  /* TODO: Insert codes to evaluate the expression. */

  print_tokens();

  return 0;
}
