#include "common.h"

#include <readline/readline.h>
#include <readline/history.h>

#include <cpu/cpu.h>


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

static int cmd_si(char *args){
    int step = atoi(args);
    cpu_exec(step);
	return 0;
}

static int cmd_q(char *args) {
    nemu_state.state = NEMU_QUIT;
	return -1;
}

// ================== table & help =========================
static struct {
  const char *name;
  const char *description;
  int (*handler) (char *); // func ptr

} cmd_table [] = {
  { "c", "Continue the execution of the program", cmd_c },
  { "q", "Exit NEMU", cmd_q },
  { "si", "si [N] go N steps", cmd_si },
};

#define NR_CMD ARRLEN(cmd_table)


// ==================== main func ===============================

void init_sdb() {
}

void exit_sdb(){
}

extern bool batch_mode;
void sdb_mainloop() {
	if (batch_mode) {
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

