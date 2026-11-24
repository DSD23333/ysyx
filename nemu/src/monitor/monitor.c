#include <getopt.h>

#include <monitor/sdb/sdb.h>
#include <monitor/gdb/gdb.h>

#include <isa.h>
#include <host/difftest.h>
#include <nemu-utils/timer.h>
#include <memory/paddr.h>
#include <device/device.h>

static char *log_file		 = NULL;
static char *img_file		 = NULL;
static char *diff_so_file    = NULL;
static int  difftest_port	 = 1234;
static char *gdb_com         = NULL;

bool use_sdb    = true ; // default
bool batch_mode = false;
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
			case 'b': batch_mode     = true;   					break;
			case 'i': img_file		 = optarg; 					break;
			case 'l': log_file		 = optarg; 					break;
			case 'd': diff_so_file   = optarg; 					break;
			case 'g': gdb_com        = optarg; use_sdb = false; break;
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

	Log("welcome to NEMU");
}
