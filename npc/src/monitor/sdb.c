#include <readline/readline.h>
#include <readline/history.h>

#include <common.h>

#include <monitor/arg_parser.h>
#include <monitor/expr.h>
#include <monitor/watchpoint.h>
#include <monitor/trace.h>

#include <host/npc-state.h>
#include <cpu/cpu.h>
#include <reg/reg.h>
#include <memory/paddr.h>

static char* rl_gets() {
  static char *line_read = NULL;
  if (line_read) {
    free(line_read);
    line_read = NULL;
  }
  line_read = readline(GREEN"(npc) " RESET);
  if (line_read && *line_read) {
    add_history(line_read);
  }
  return line_read;
}

static int cmd_c(char *args) {
  cpu_exec(-1);
  return 0;
}

static int cmd_si(char *args){
    int step = 0;
    if(parse(args, "d", &step)==0){
        cpu_exec(step);
    }
    return 0;
}
static int cmd_x(char *args) {
    int num;
    uint32_t addr;
    if(parse(args, "dx", &num, &addr) == 0){
        for(int i = 0; i < num; i++){
            word_t data = paddr_read(addr + i*4, 4);
            printf(YELLOW"0x" RESET"%08x\n",data);
        }
    }
  return 0;
}

static int cmd_info(char *args){
    char c;
    if(parse(args, "c", &c) == 0){
        switch (c) {
            case 'r': reg_display(); break;
            case 'p': pc_display(); break;
            case 'w': print_wp(); break;
            default: printf("no implement display target\n");
        }
    }
    return 0;
}

static int cmd_p(char *args){
    bool success = 1;
    uint32_t res = expr(args, &success);
    if(success) printf("res = 0x%08x|%u\n",res,res);
    return 0;
}

static int cmd_w(char *arg){
    if(arg == NULL){printf("i need a expr\n"); return 0;}
    WP *wp = new_wp(arg);
    if(wp==NULL){printf("new a wp error, maybe your expr is wrong or there is no wp unused plz release some\n");}
    return 0;
}
static int cmd_d(char *arg){
    int idx;
    if(parse(arg, "d", &idx)==0){free_wp(idx);}
    else {printf("i need a num\n");}
    return 0;
}
static int cmd_itrace(char *arg){
    print_itrace();
    return 0;
}
static int cmd_set_mtrace(char *arg){
    uint32_t st; uint32_t ed;
    if(parse(arg, "xx", &st, &ed)==0){
		set_mtrace(st, ed);
	}
    return 0;
}
static int cmd_mtrace(char *arg){
    print_mtrace();
    return 0;
}
static int cmd_ftrace(char *arg){
    print_ftrace();
    return 0;
}
static int cmd_q(char *args) {
    npc_state.state = NPC_QUIT;
    sim_exit();
    return -1;
}

static struct {
  const char *name;
  const char *description;
  int (*handler) (char *); // func ptr

} cmd_table [] = {
  { "c", "Continue the execution of the program", cmd_c },
  { "q", "quit the NPC", cmd_q },
  { "si", "step N", cmd_si },
  { "x", "scan mem around addr N", cmd_x },
  { "info", "show info of reg, p, or wp", cmd_info },
  { "p", "calcu expr", cmd_p },
  { "w", "add wp", cmd_w },
  { "d", "del wp", cmd_d },
  { "itrace", "print the iringbuf", cmd_itrace},
  { "set_mtrace", "enter hi and low addr for mtrace range", cmd_set_mtrace},
  { "mtrace", "print the mringbuf", cmd_mtrace},
  { "ftrace", "print the ftrace", cmd_ftrace},
};

#define NR_CMD ARRLEN(cmd_table)

void init_sdb(){
     init_regex();
	 IFDEF(CONFIG_WATCHPOINT, init_wp_pool());
	 IFDEF(CONFIG_ITRACE, 	  init_itrace());
	 IFDEF(CONFIG_MTRACE, 	  init_mtrace());
	 IFDEF(CONFIG_FTRACE, 	  init_ftrace());
}

bool batch_mode = 0;
void sdb_mainloop() {
	if (batch_mode) {
		cpu_exec(-1);
		sim_exit();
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
    

    int i;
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

