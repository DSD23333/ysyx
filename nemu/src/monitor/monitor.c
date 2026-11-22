#include <getopt.h>

#include <isa.h>
#include <monitor/sdb/sdb.h>
#include <monitor/gdb/gdb.h>
#include <nemu-utils/timer.h>
#include <host/difftest.h>
#include <memory/paddr.h>
#include <device/device.h>

static void welcome() {
  Log("Trace: %s", MUXDEF(CONFIG_TRACE, ANSI_FMT("ON", ANSI_FG_GREEN), ANSI_FMT("OFF", ANSI_FG_RED)));
  IFDEF(CONFIG_LOG, Log("LOG info will write to disk"));
  Log("Build time: %s, %s", __TIME__, __DATE__);
  printf("Welcome to %s-NEMU!\n", ANSI_FMT(str(__GUEST_ISA__), ANSI_FG_YELLOW ANSI_BG_RED));
  printf("For help, type \"help\"\n");
}
static char *log_file		 = NULL;
static char *img_file		 = NULL;
static char *diff_so_file    = NULL;
static int  difftest_port	 = 1234;
static char *gdb_com         = NULL;

bool use_sdb = 1;
bool batch_mode;
static int parse_args(int argc, char *argv[]) {
	const struct option longopt_tab[] = {
		{"log"  , required_argument, NULL, 'l'},
		{"diff" , required_argument, NULL, 'd'},
		{"gdbcom",required_argument, NULL, 'g'},
		{0, 0, NULL, 0 },
	};
	int o;

	while ( (o = getopt_long(argc, argv, "-b-l:-i:-d:-g:", longopt_tab, NULL)) != -1) {
		switch (o) {
			case 'b': batch_mode     = 1;      break;
			case 'i': img_file		 = optarg; printf("%s\n", img_file); break;
			case 'l': log_file		 = optarg; break;
			case 'd': diff_so_file   = optarg; break;
			case 'g': gdb_com        = optarg; use_sdb = 0; break;
			default: // error happen
				exit(0);
		}
	}
	return 0;
}

void init_monitor(int argc, char *argv[]) {

	parse_args(argc, argv);

	init_rand();

	init_mem();                         // set a spcace for img
	init_isa();                         // load default deadbeef img and reset GPR
	long img_size = load_img(img_file); // if(img_file) load img to the mem

	IFDEF(CONFIG_DIFFTEST, init_difftest(diff_so_file, img_size, difftest_port));
	IFDEF(CONFIG_DEVICE,   init_device());

	if(use_sdb){
		init_sdb();
	}else {
		if(!init_gdb(gdb_com)) assert(0);
	}

	welcome();
}
