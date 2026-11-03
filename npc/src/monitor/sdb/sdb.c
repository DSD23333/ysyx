#include <readline/readline.h>
#include <readline/history.h>

#include <common.h>

#include <monitor/sdb/arg_parser.h>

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
};

#define NR_CMD ARRLEN(cmd_table)

void init_sdb(){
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

