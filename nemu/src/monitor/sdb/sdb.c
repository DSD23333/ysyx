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

#include <isa.h>
#include <cpu/cpu.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include "sdb.h"
#include "common.h"
#include "macro.h"
#include "memory/paddr.h"
#include "utils.h"

static int is_batch_mode = false;

void init_regex();
void init_wp_pool();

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


// ================== args handle ===================
#include <ctype.h>

int isNum(const char *str) {
    if (str == NULL) return 0;
    
    while (*str && isspace((unsigned char)*str)) {
        str++;
    }
    
    if (*str == '+' || *str == '-') {
        str++;
    }
    
    if (*str == '\0' || !isdigit((unsigned char)*str)) {
        return 0;
    }
    
    while (*str) {
        if (!isdigit((unsigned char)*str)) {
            return 0;
        }
        str++;
    }
    
    return 1;
}

char isSingleChar(const char *str){
    if(str == NULL) return 0;
    while (*str && isspace((unsigned char)*str)) {
        str++;
    }
    if (*(str + 1 )  != '\0') return 0;

    return *str;
}

int isHex(char *str){
    if(*str != '0'|| *(str + 1) != 'x'){
        printf("plz use 0xdeafbeef format >_<!\n");
        return 0;
    }
    str += 2;
    if(*str == ' ' || *str == '\0'){
        printf("error hex format after 0x\n");
        return 0;
    }

    int count = 0;
    char c;
    uint32_t res;
    while (*str != '\0') {
        c = *str;
        res = (uint32_t)strtoul(&c, NULL, 16);
        if(res == 0 && c != '0'){
            printf("num out of HEX appear\n");
            return 0;
        }
        str ++;
        count ++;
    }
    if(count > 8) {
        printf("num goes beyond 32b...\n");
        return 0;
    }
    else {
        return 1;
    }
}

uint32_t getHex(char *str){
    uint32_t res;
    res = (uint32_t)strtoul(str, NULL, 16);
    return res;
}

// ================== cmd func ======================
static int cmd_c(char *args) {
  cpu_exec(-1);
  return 0;
}


static int cmd_q(char *args) {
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
            printf("watchpoint in building...\n");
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

