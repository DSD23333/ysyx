#include <stdio.h>
#include <stdlib.h>
// NOTE: regex lib cause strange leak problem, we can close san tool tmply
#include <sanitizer/lsan_interface.h>
#include <regex.h>

#include <macro.h>
#include <monitor/sdb/expr.h>
#include <isa.h>

char *type_table[] = {
  "INIT", "NOTYPE","ERROR",

  "ADD", "SUB", "MUT", "DIV", "DREF",
  "EQ", "NEQ", "LOGIC_AND",
  "HEX", "REG", "VAR", "UINT",
  "L", "R",
};

typedef struct {
  const char *regex;
  int type;
} rule;

static rule rules[] = {
    // note: + at least one, * at least zero
    {"\\+ *[+/\\-]+", TK_ERROR},
    {"\\- *[+/]+", TK_ERROR},
    {"\\* *[+/\\-]+", TK_ERROR},
    {"\\/ *[+/*\\-]+", TK_ERROR},

    {"\\- *\\- *[+*/\\-]+", TK_ERROR}, // --+
    {"\\( *[+/\\-]+", TK_ERROR}, // (+-/

    {" +", TK_NOTYPE},
    {"\n+", TK_NOTYPE}, // note there is \n in test set we gen
    
    {"\\$(\\$0|ra|sp|gp|tp|t[0-6]|s[0-9]|s1[01]|a[0-7]|pc)", TK_REG},
    {"0x[0-9a-fA-F]{1,8}", TK_HEX},
    {"[1-9][0-9]*u", TK_UINT},
    {"0+u", TK_UINT},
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
//NOTE: call me in sbd init
void init_regex() {
	char error_msg[128];
		for (int i = 0; i < NR_REGEX; i ++) {

		IFDEF(CONFIG_CC_ASAN, __lsan_disable());
    	int ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
		IFDEF(CONFIG_CC_ASAN, __lsan_enable());

    	if (ret != 0) {
    		regerror(ret, &re[i], error_msg, 128);
    		printf("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    		exit(1);
    	}
	}
}
void free_regex(){
	for (int i = 0; i < NR_REGEX; i ++) {
		regfree(&re[i]);
    }
}

#define TOKENLEN 16
#define TOKENNUM 32
typedef struct token {
  int type;
  char str[TOKENLEN];
  uint32_t value;
} Token;
Token tokens[TOKENNUM] = {0};

static void clean_tokens(){
  for(int i = 0; i < TOKENNUM; i++){
    tokens[i].type = TK_INIT;
    for(int j = 0; j < TOKENLEN; j++){
      tokens[i].str[j] = 0;
    }
  }
}
static void print_tokens()__attribute_used__;
static void print_tokens(){
    int i = 0;
    while (tokens[i].type != TK_INIT) {
        printf("type:  %s\t",type_table[tokens[i].type]);
        printf("str:   %10s ",tokens[i].str);
        printf("value: 0x%08x|%u\n", tokens[i].value,tokens[i].value);
        i ++;
    }
}

#define TYPE_MATCH   rules[i].type
#define TYPE_STORE_0 tokens[j+0].type
#define TYPE_STORE_1 tokens[j+1].type
#define STR_STORE    tokens[j].str
#define VALUE_STORE  tokens[j].value

#define STR_MATCH_CHAR(idx) e[position + idx]
#define STR_STORE_CAHR(idx) tokens[j].str[idx]
#define STORE_ALL_CAHR for(int k = 0; k < match_len; k++){STR_STORE_CAHR(k) = STR_MATCH_CHAR(k);}

bool make_token(char *e){
    clean_tokens();
    int position = 0;
    int j = 0; // tokens[j]
    int i;     // rule in match
    regmatch_t pmatch;

    while (e[position] != '\0') {
        for (i = 0; i < NR_REGEX; i ++) {
            if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
                int match_len           = pmatch.rm_eo;
                int actural_pos_add_len = 0;
                int new_token_count     = 0;

                if(TYPE_MATCH == TK_ERROR) {printf("format error >_<! %s\n", &(e[position])); return false;}
                if(TYPE_MATCH == TK_NOTYPE){actural_pos_add_len = match_len; goto end;}
                if(match_len > TOKENLEN - 1 || j > TOKENNUM -2){printf("token length out of range :(\n");return false;}

                if(TYPE_MATCH == TK_L  )      {actural_pos_add_len = 1; new_token_count = 1; TYPE_STORE_0=TYPE_MATCH; STORE_ALL_CAHR; goto end;}
                if(TYPE_MATCH == TK_R  )      {actural_pos_add_len = 1; new_token_count = 1; TYPE_STORE_0=TYPE_MATCH; STORE_ALL_CAHR; goto end;}

                if(TYPE_MATCH == TK_LOGIC_AND){actural_pos_add_len = 2; new_token_count = 1; TYPE_STORE_0=TYPE_MATCH; STORE_ALL_CAHR; goto end;}
                if(TYPE_MATCH == TK_EQ       ){actural_pos_add_len = 2; new_token_count = 1; TYPE_STORE_0=TYPE_MATCH; STORE_ALL_CAHR; goto end;}
                if(TYPE_MATCH == TK_NEQ      ){actural_pos_add_len = 2; new_token_count = 1; TYPE_STORE_0=TYPE_MATCH; STORE_ALL_CAHR; goto end;}

                if(TYPE_MATCH == TK_ADD)      {actural_pos_add_len = 1; new_token_count = 1; TYPE_STORE_0=TYPE_MATCH; STORE_ALL_CAHR; goto end;}
                if(TYPE_MATCH == TK_SUB)      {actural_pos_add_len = 1; new_token_count = 1; TYPE_STORE_0=TYPE_MATCH; STORE_ALL_CAHR; goto end;}
                if(TYPE_MATCH == TK_DIV)      {actural_pos_add_len = 1; new_token_count = 1; TYPE_STORE_0=TYPE_MATCH; STORE_ALL_CAHR; goto end;}
                if(TYPE_MATCH == TK_MUT){
                    STORE_ALL_CAHR;
                    if(
                        tokens[j-1].type == TK_VAR  ||
                        tokens[j-1].type == TK_REG  ||
                        tokens[j-1].type == TK_HEX  ||
                        tokens[j-1].type == TK_UINT
                    ){
                        TYPE_STORE_0 = TK_MUT;
                    }else{
                        TYPE_STORE_0 = TK_DEREF;
                    }
                    actural_pos_add_len = 1; new_token_count = 1; goto end;
                }
                if(TYPE_MATCH == TK_HEX){
                    TYPE_STORE_0 = TYPE_MATCH; STORE_ALL_CAHR;
                    char *error; VALUE_STORE = (uint32_t)strtoul(STR_STORE, &error, 16);
                    if(*error != '\0'){printf("error when hex 2 num\n"); return false;}
                    actural_pos_add_len = match_len; new_token_count = 1; goto end;
                }
                if (TYPE_MATCH == TK_REG) {
                    TYPE_STORE_0 = TYPE_MATCH; STORE_ALL_CAHR;
                    VALUE_STORE =  isa_reg_str2val((STR_STORE)+1); // 1 is for '$' leader char in reg
                    actural_pos_add_len = match_len; new_token_count = 1; goto end;
                }
                if (TYPE_MATCH == TK_VAR) {
                    TYPE_STORE_0 = TYPE_MATCH; STORE_ALL_CAHR;
                    //TODO: VALUE_STORE =  get_var_value((STR_STORE));
                    actural_pos_add_len = match_len; new_token_count = 1; goto end;
                }
                if (TYPE_MATCH == TK_UINT) {
                    TYPE_STORE_0 = TYPE_MATCH; STORE_ALL_CAHR;
                    VALUE_STORE  = (uint32_t)atoi(STR_STORE);
                    actural_pos_add_len = match_len; new_token_count = 1; goto end;
                }

                end:
                position += actural_pos_add_len;
                j        += new_token_count;
                break;
            }
        }
    }

    // print_tokens();
    return true;
}
