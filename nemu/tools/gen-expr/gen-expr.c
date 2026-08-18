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

#include <errno.h>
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
  char *expr = calloc(3 + 1,sizeof(char)); // 1 is for \0
  snprintf(expr,4,"%d",num); // 4 is the size of buffer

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
    case 1: return concat("(", gen_rand_expr(), ")");
    default: return concat(gen_rand_expr(), gen_rand_op(), gen_rand_expr());
  }
}


// mian=================================================================

int main(int argc, char *argv[]) {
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
      printf("gen again\n");
      goto gen;
    }

    sprintf(code_buf, code_format, expr);

    FILE *fp = fopen("/tmp/.code.c", "w");
    assert(fp != NULL);
    fputs(code_buf, fp);
    fclose(fp);

    int ret = system("gcc /tmp/.code.c -o /tmp/.expr");
    if (ret != 0) continue;
    //
    // fp = popen("/tmp/.expr 2>/dev/null", "r");
    // assert(fp != NULL);
    //
    // int has_error = 0;
    // while (fgets(stdout_buf, sizeof(stdout_buf), fp) != NULL) {
    //   if (strstr(stdout_buf, "error") || strstr(stdout_buf, "Error") || 
    //       strstr(stdout_buf, "failed") || strstr(stdout_buf, "FAILED")) {
    //       has_error = 1;
    //       break;
    //   }
    // }
    // if(has_error){
    //   assert(0);
    //   goto gen;
    // }
    //
    // exec again
    fp = popen("/tmp/.expr", "r");
    assert(fp != NULL);

    int result;
    ret = fscanf(fp, "%d", &result);
    pclose(fp);

    printf("%u %s\n", result, expr);
  }
  return 0;
}
