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

#include <nemu-utils/read_trace.h>

#include <monitor/sdb/sdb_cmd_parser.h>
#include <monitor/sdb/expr.h>
#include <monitor/sdb/watchpoint.h>
#include <monitor/sdb/trace.h>

#include <memory/paddr.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>


static int is_batch_mode = false;

static char* rl_gets() {
  static char *line_read = NULL;
  if (line_read) {
    free(line_read);
    line_read = NULL;
  }
  line_read = readline(ANSI_FG_GREEN"(nemu) "ANSI_NONE);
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
    int step = 0;
    if(parse(args, "d", &step)==0){
        cpu_exec(step);
    }
    return 0;
}

static int cmd_info(char *args){
    char c;
    if(parse(args, "c", &c) == 0){
        switch (c) {
            case 'r': isa_reg_display(); break;
            case 'w': print_wp(); break;
            default: printf("no implement display target\n");
        }
    }
    return 0;
}

static int cmd_x(char *arg){
    int num;
    uint32_t addr;
    if(parse(arg, "dx", &num, &addr) == 0){
        for(int i = 0; i < num; i++){
            word_t data = paddr_read(addr + i*4, 4);
            printf(ANSI_FG_CYAN"0x"ANSI_NONE"%08x\n",data);
        }
    }
    return 0;
}
static int cmd_p(char *arg){
    if(arg == NULL){printf("i need a expr\n"); return 0;}
    bool success = 0;
    expr(arg, &success);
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
    int idx;
    if(parse(arg, "d", &idx)==0){
        free_wp(idx);
    }
    return 0;
}

static int cmd_itrace(char *arg){
    print_itrace();
    return 0;
}

static int cmd_set_mtrace(char *arg){
	paddr_t st = 0; paddr_t ed = 0;
    if(parse(arg, "xx", &st, &ed)==0){
		set_mtrace(st, ed);
    }
    return 0;
}
static int cmd_mtrace(char *arg){
    print_mtrace();
    return 0;
}
static int cmd_dtrace(char *arg){
    print_dtrace();
    return 0;
}

static int cmd_ftrace(char *arg){
    print_ftrace();
    return 0;
}
static int cmd_etrace(char *arg){
    print_etrace();
    return 0;
}

static int cmd_read(char *arg){
	paddr_t addr = 0;
    if(parse(arg, "x", &addr)==0){
    	print_extern_disasm_line(addr);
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
  { "p", "p expr", cmd_p },
  { "w", "w expr", cmd_w },
  { "d", "d idx", cmd_d },
  { "itrace", "print the iring buf", cmd_itrace},
  { "set_mtrace", "enter hi and low addr for mtrace range", cmd_set_mtrace},
  { "mtrace", "print the mring buf", cmd_mtrace},
  { "dtrace", "print the dring buf", cmd_dtrace},
  { "ftrace", "show the func trace", cmd_ftrace},
  { "etrace", "show the sys trace", cmd_etrace},
  { "read", "show disasm of any safe addr", cmd_read},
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

void sdb_set_batch_mode() {is_batch_mode = true;}

void init_sdb() {
    init_regex();

	IFDEF(CONFIG_WATCHPOINT,    init_wp_pool());
    IFDEF(CONFIG_ITRACE,        init_itrace());
    IFDEF(CONFIG_MTRACE,        init_mtrace());
    IFDEF(CONFIG_ETRACE,        init_etrace());
    IFDEF(CONFIG_FTRACE,        init_ftrace());
    IFDEF(CONFIG_DTRACE,        init_dtrace());
    IFDEF(CONFIG_DEAD_LOOP_CAP, init_dead_loop());
}

void exit_sdb(){
	free_regex();
}

void sdb_mainloop() {
	//FIXME: why do we need to call cpu run in sdb when batch
	// do we need sdb in batch mode ??
	if (is_batch_mode) {
		cmd_c(NULL);
		goto EXIT;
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
				goto EXIT; // when handler comes error, quit the loop
				}
				break;
			}
		}
		if (i == NR_CMD) { printf(">_<! Unknown command '%s'\n", cmd); }
	}

EXIT:
	exit_sdb();
}

