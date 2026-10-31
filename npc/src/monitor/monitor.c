#include <common.h>
#include <getopt.h>

#include <npc-utils/disasm.h>
#include <npc-utils/log.h>
#include <host/difftest.h>
#include <memory/paddr.h>
#include <cpu/cpu.h>
#include <device/device.h>

static char *log_file		 = NULL;
static char *img_file		 = NULL;
static char *elf_file		 = NULL;
static char *diff_so_file    = NULL;
static int difftest_port	= 1234;

void load_elf(char *filename);

void init_sdb();


static int parse_args(int argc, char *argv[]) {
	const struct option longopt_tab[] = {
		{"log"  , required_argument, NULL, 'l'},
		{"elf"  , required_argument, NULL, 'e'},
		{"diff" , required_argument, NULL, 'd'},
		{0, 0, NULL, 0 },
	};
	int o;

	while ( (o = getopt_long(argc, argv, "-b-l:-i:-e:-d:", longopt_tab, NULL)) != -1) {
		switch (o) {
			case 'b': extern bool batch_mode; batch_mode = 1; break;
			case 'i': img_file		 = optarg; break;
			case 'l': log_file		 = optarg; break;
			case 'e': elf_file		 = optarg; break;
			case 'd': diff_so_file = optarg; break;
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
	IFDEF(CONFIG_FTRACE,   load_elf(elf_file));
	IFDEF(CONFIG_TRACE,	   init_disasm());
	IFDEF(CONFIG_DIFFTEST, init_difftest(diff_so_file, img_size, difftest_port));
	IFDEF(CONFIG_DEVICE, init_device());

	init_sdb();

	Log("welcome to NPC");
}
