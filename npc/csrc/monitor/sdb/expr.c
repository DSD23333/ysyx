#include <regex.h>
#include <macro.h>
#include <stdio.h>
#include <stdint.h>

enum {
    TK_INIT = 0,TK_NOTYPE,TK_ERROR,

    TK_ADD, TK_SUB, TK_MUT, TK_DIV, TK_DEREF,
    TK_EQ, TK_NEQ, TK_LOGIC_AND,
    TK_HEX, TK_REG, TK_VAR, TK_UINT,
    TK_L, TK_R,
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wwritable-strings"
char *type_table[] = {
  "INIT", "NOTYPE","ERROR",

  "ADD", "SUB", "MUT", "DIV", "DREF",
  "EQ", "NEQ", "LOGIC_AND",
  "HEX", "REG", "VAR", "UINT",
  "L", "R",
};
#pragma clang diagnostic pop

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

    {"0[0-9a-tvA-Z]+", TK_ERROR}, // 01 0a
    {"[0-9]+[a-tv-zA-Z]+", TK_ERROR}, // 1a ignore char u

    {"\\+ *[+/\\-]+", TK_ERROR},
    {"\\- *[+/]+", TK_ERROR},
    {"\\* *[+/\\-]+", TK_ERROR},
    {"\\/ *[+/*\\-]+", TK_ERROR},

    {"\\- *\\- *[+*/\\-]+", TK_ERROR}, // --+
    {"\\( *[+/\\-]+", TK_ERROR}, // (+-/

    {"[1-9][0-9]*u", TK_UINT}, // not support 0u
    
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
  char error_msg[128];

  for (int i = 0; i < NR_REGEX; i ++) {
    int ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      printf("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}

#define TOKENLEN 16
#define TOKENNUM 32
typedef struct token {
  int type;
  char str[TOKENLEN];
  uint32_t value;
} Token;
static Token tokens[TOKENNUM] = {0};

static void clean_tokens(){
  for(int i = 0; i < TOKENNUM; i++){
    tokens[i].type = TK_INIT;
    for(int j = 0; j < TOKENLEN; j++){
      tokens[i].str[j] = 0;
    }
  }
}
static void print_tokens(){
    int i = 0;
    while (tokens[i].type != TK_INIT) {
        printf("%s\t\t",type_table[tokens[i].type]);
        printf("%s\n",tokens[i].str);
        i ++;
    }
}

#define TYPE_MATCH rules[i].type
static bool make_token(char *e){
    clean_tokens();
    int position = 0;
    int j = 0; // tokens[j]
    int i;     // rule in match
    regmatch_t pmatch;

    while (e[position] != '\0') {
        j++; //NOTE: update idx once in a new loop
        if(j == TOKENNUM){
            printf("too much tokens :(\n");
            return false;
        }
        for (i = 0; i < NR_REGEX; i ++) {
            if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
                int match_len           = pmatch.rm_eo;
                int actural_pos_add_len = 0;

                if(TYPE_MATCH == TK_NOTYPE){actural_pos_add_len = match_len; goto end;}
                if(TYPE_MATCH == TK_ERROR) {printf("error >_<!\n"); return false;}

                end:
                position += actural_pos_add_len;
            }
        }
    }
    return true;
}
