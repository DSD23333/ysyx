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

#include "common.h"
#include "macro.h"
#include "utils.h" // color

#include <assert.h>
#include <isa.h>
#include <cpu/cpu.h>

#include <readline/readline.h>
#include <readline/history.h>

#include <monitor/sdb/arg_handler.h>
#include <monitor/sdb/expr.h>
#include <monitor/sdb/watchpoint.h>
#include <monitor/sdb/trace.h>

#include "memory/paddr.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>



static int is_batch_mode = false;

// for init the sdb
void init_regex();
void init_wp_pool();
void init_iringbuf();

static char* rl_gets() {
  static char *line_read = NULL;

  if (line_read) {
    free(line_read);
    line_read = NULL;
  }

  line_read = readline("(nemu) ");

  if (line_read && *line_read) {
    add_history(line_read);
  }

  return line_read;
}


// ================== cmd func ======================
static int cmd_c(char *args) {
  cpu_exec(-1);
  return 0;
}

static int cmd_q(char *args) {
    nemu_state.state = NEMU_QUIT;
  return -1;
}

static int cmd_help(char *args);

static int cmd_si(char *args){
    if(isNum(args)) {
        int step = atoi(args);
        cpu_exec((uint64_t) step);
    }
    else {
        printf("format of N is wrong, try again\n");
    }
    return 0;
}

static int cmd_info(char *args){
    char c = isSingleChar(args);
    if(c)  {
        if(c == 'r'){
            isa_reg_display();
            return 0;
        }
        else if (c == 'w') {
            print_wp();
            return 0;
        }
    }
    printf("error with the arg you pass >_<!\n");
    return 0;
}

static int cmd_x(char *arg){
    char *token;

    token = strtok(arg, " ");
    int num;
    if(isNum(token)){
        num = atoi(token);
    }
    else {
        printf("i need N!\n");
        return 0;
    }

    uint32_t addr;
    token = strtok(NULL, " ");
    if(token != NULL) {
        if(isHex(token)){
            addr = getHex(token);
        }
        else {
            printf("i need a addr in HEX\n");
            return 0;
        }
    }
    else {
        printf("i need a addr in HEX\n");
        return 0;
    }

    // detect if there more arg
    token = strtok(NULL, " ");
    if(token != NULL){
        printf("too much args\n");
        return 0;
    }

    // arg format pass, handling
    for(int i = 0; i < num; i++){
        word_t data = paddr_read(addr + i*4, 4);
        printf(ANSI_FG_CYAN"0x"ANSI_NONE"%08x\n",data);
    }
    return 0;
}
static int cmd_p(char *arg){
  if(arg == NULL){
    printf("i need expr\n");
    return 0;
  }

    bool success = 0;
    expr(arg, &success);

    return 0;
}

// the TEST_NUM need set manually.
#define TEST_NUM 1000
static int cmd_p_test(char *arg){
  FILE *fp = fopen("./tools/gen-expr/build/expr.txt", "r");
  assert(fp != NULL);

  int error_expr[TEST_NUM]; int error_expr_idx = 0;
  int pass = 0;
  char *str = calloc(536 + 100, sizeof(char));
  for(int i = 1; i<=TEST_NUM;i++){
    printf("============turn now:%d pass:%d\n==================\n",i,pass);

    int ret = fscanf(fp,"%s", str);
    assert(ret);
    uint32_t right_res = (uint32_t)atoi(str);
    printf("this turn right res is      ===== %u =====\n",right_res);
    str = fgets(str, 536 + 99, fp);

    bool success;
    uint32_t res = expr(str, &success);
    printf("our res is %u\n",res);

    if(res != right_res){
      error_expr[error_expr_idx] = i;
      error_expr_idx++;
    }
    else {
      pass ++;
    }
  }

  if(pass == TEST_NUM){
    printf("=======--------------------========\n");
    printf("=======all test pass !!    ========\n");
    printf("=======--------------------========\n");
  }
  else {
    printf("=======the idx of error expr:======\n");
    for(int j = 0; j<error_expr_idx;j++){
      printf("%d\n",error_expr[j]);
    }
  }
  return 0;
}

static int cmd_w(char *arg){
    if(arg == NULL){printf("i need a expr\n"); return 0;}

  WP *wp = new_wp(arg);
  if(wp==NULL){
      printf("new a wp error, maybe your expr is wrong or there is no wp unused plz release some\n");
  }
  return 0;
}
static int cmd_d(char *arg){
  if(isNum(arg)){
    int idx = atoi(arg);
    free_wp(idx);
  }
  else {
    printf("i need a num\n");
  }
    return 0;
}

static int cmd_iringbuf(char *arg){
    print_iringbuf();
    return 0;
}

static int cmd_mtrace_range(char *arg){
    printf("no implement\n");
    return 0;
}
static int cmd_mringbuf(char *arg){
    print_mringbuf();
    return 0;
}

// ================== table & help =========================
static struct {
  const char *name;
  const char *description;
  int (*handler) (char *); // func ptr

} cmd_table [] = {
  { "help", "Display information about all supported commands", cmd_help },
  { "c", "Continue the execution of the program", cmd_c },
  { "q", "Exit NEMU", cmd_q },
  { "si", "si [N] go N steps", cmd_si },
  { "info", "info r -> reg | info w -> watchpoint", cmd_info },
  { "x", "x N expr", cmd_x },
  { "p", "p expr", cmd_p },
  { "p_test", "test the p inst", cmd_p_test },
  { "w", "w expr", cmd_w },
  { "d", "d idx", cmd_d },
  { "iringbuf", "print the iring buf", cmd_iringbuf },
  { "mtrce_range", "enter hi and low addr for mtrace range", cmd_mtrace_range},
  { "mringbuf", "print the mring buf", cmd_mringbuf },

  /* TODO: Add more commands */

};

#define NR_CMD ARRLEN(cmd_table)

static int cmd_help(char *args) {
  /* extract the first argument */
  char *arg = strtok(NULL, " ");
  int i;

  if (arg == NULL) {
    /* no argument given */
    for (i = 0; i < NR_CMD; i ++) {
      printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
    }
  }
  else {
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(arg, cmd_table[i].name) == 0) {
        printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
        return 0;
      }
    }
    printf("Unknown command '%s'\n", arg);
  }
  return 0;
}




// ==================== main func ===============================

void sdb_set_batch_mode() {
  is_batch_mode = true;
}

// called in monitor init
void init_sdb() {
  /* Compile the regular expressions. */
  init_regex();

  /* Initialize the watchpoint pool. */
  init_wp_pool();

  // init iringbuf
  init_iringbuf();
  init_mringbuf();
}

void sdb_mainloop() {
  if (is_batch_mode) {
    cmd_c(NULL);
    return;
  }

  for (char *str; (str = rl_gets()) != NULL; ) {
    char *str_end = str + strlen(str); // the poistion of '\0'

    /* extract the first token as the command */
    char *cmd = strtok(str, " ");
    if (cmd == NULL) { continue; }

    // the rest str are args, which need futher handle
    char *args = cmd + strlen(cmd) + 1; // the first char of args (include space)
    if (args >= str_end) args = NULL;
    
#ifdef CONFIG_DEVICE
    extern void sdl_clear_event_queue();
    sdl_clear_event_queue();
#endif

    int i;
    // NR_CMD is len of task cmd_table
    for (i = 0; i < NR_CMD; i ++) {

      if (strcmp(cmd, cmd_table[i].name) == 0) {
        if (cmd_table[i].handler(args) < 0) {
            return; // when handler comes error, quit the loop
        }
        break;
      }

    }

    if (i == NR_CMD) { printf(">_<! Unknown command '%s'\n", cmd); }
  }
}

