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

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include <string.h>

#define BUFSIZE 536
static char code_buf[BUFSIZE + 128] = {}; // a little larger than `buf`
static char *code_format =
"#include <stdio.h>\n"
"int main() { "
"  unsigned result = %s; "
"  printf(\"%%u\", result); "
"  return 0; "
"}";

int choose(int n){
  return rand() % n;
}

char *gen_num(){
  // note: the snprintf will consider neg int which will append a '-' op in str first
  // this consideration cause warning about size we set
  // so we need to cliam uint32_t
  // snprintf ensure \0

  uint32_t num = rand() % 1000; // max = 3 digits
  char *expr = calloc(3 + 1 + 1,sizeof(char)); // two '1' is for \0 and 'u'
  snprintf(expr,5,"%du",num); // 4 is the size of buffer

  return expr;
}

char *gen_rand_op(){
  int num = rand() % 4;
  char *rand_op = calloc(2,sizeof(char));
  switch (num) {
    case 0: rand_op[0] = '+';break;
    case 1: rand_op[0] = '-';break;
    case 2: rand_op[0] = '*';break;
    case 3: rand_op[0] = '/';break;
    default:rand_op[0] = '+';
  }
  return rand_op;
}

char *concat(char *s0, char *s1, char *s2){

  int len0 = 0;
  int len1 = 0;
  int len2 = 0;

  for(int i = 0; s0[i] != '\0'; i++){
    len0 ++;
  }
  for(int j = 0; s1[j] != '\0'; j++){
    len1 ++;
  }
  for(int z = 0; s2[z] != '\0'; z++){
    len2 ++;
  }
  
  char *expr = calloc(len0 + len1 + len2 + 1, sizeof(char));

  int idx = 0;
  for(int q = 0; q < len0; q ++){
    expr[idx] = s0[q];
    idx++;
  }
  for(int p = 0; p < len1; p ++){
    expr[idx] = s1[p];
    idx++;
  }
  for(int w = 0; w < len2; w ++){
    expr[idx] = s2[w];
    idx++;
  }

  return expr;
}

char *gen_rand_expr(){
  switch (choose(3)) {
    case 0: return gen_num();
    case 1: {
      char *inner = gen_rand_expr();
      char *result = concat("(", inner, ")");
      free(inner);
      return result;
    }
    default: {
      char *left = gen_rand_expr();
      char *op = gen_rand_op();
      char *right = gen_rand_expr();
      char *result = concat(left, op, right);
      free(left);
      free(op);
      free(right);
      return result;
    }
  }
}

// mian=================================================================

int main(int argc, char *argv[]) {
  FILE *output = fopen("expr.txt","w");
  assert(output != NULL);

  int seed = time(0);
  srand(seed);
  int loop = 1;
  if (argc > 1) {
    sscanf(argv[1], "%d", &loop);
  }
  int i;
  for (i = 0; i < loop; i ++) {
    char *expr;
gen:
    expr = gen_rand_expr();
    if(strlen(expr) > BUFSIZE){
      printf("============gen again for tokens too long=====================\n");
      goto gen;
    }

    sprintf(code_buf, code_format, expr);

    FILE *fp = fopen("/tmp/.code.c", "w");
    assert(fp != NULL);
    fputs(code_buf, fp);
    fclose(fp);

    int ret = system("gcc /tmp/.code.c -o /tmp/.expr");
    if (ret != 0) continue;

    fp = popen("/tmp/.expr", "r");
    assert(fp != NULL);

    int result;
    ret = fscanf(fp, "%d", &result);
    int status = pclose(fp);
    if(WIFEXITED(status) != 0){
      printf("==============gen again for divison error=====================\n");
      goto gen;
    }

    printf("%u %s\n", result, expr);
    fprintf(output,"%u %s\n", result, expr);
  }

  fclose(output);
  return 0;
}
