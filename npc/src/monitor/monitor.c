#include <common.h>
#include <getopt.h>

#include <monitor/sdb/sdb.h>
#include <monitor/gdb/gdb.h>
#include <npc-utils/log.h>
#include <host/difftest.h>
#include <memory/paddr.h>
#include <cpu/cpu.h>
#include <device/device.h>

static char *log_file		 = NULL;
static char *img_file		 = NULL;
static char *diff_so_file    = NULL;
static int  difftest_port	 = 1234;
static char *gdb_com         = NULL;


bool use_sdb = 1;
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
			case 'b': extern bool batch_mode; batch_mode = 1; break;
			case 'i': img_file		 = optarg; break;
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

	long img_size =				load_img(img_file);
	sim_init(); // cpu_state will init for difftest_init

	IFDEF(CONFIG_LOG,      load_log(log_file));
	IFDEF(CONFIG_DIFFTEST, init_difftest(diff_so_file, img_size, difftest_port));
	IFDEF(CONFIG_DEVICE, init_device());

	if(use_sdb){
		init_sdb();
	}else {
		if(!init_gdb(gdb_com)) assert(0);
	}

	Log("welcome to NPC");
}
