#include <getopt.h>

#include <nemu-utils/timer.h>
#include <nemu-utils/log.h>
#include <nemu-utils/disasm.h>
#include <nemu-utils/read_trace.h>

#include <host/difftest.h>
#include <monitor/sdb/sdb.h>

#include <memory/paddr.h>
#include <device/device.h>
#include <isa.h>

static void welcome() {
  Log("Trace: %s", MUXDEF(CONFIG_TRACE, ANSI_FMT("ON", ANSI_FG_GREEN), ANSI_FMT("OFF", ANSI_FG_RED)));
  IFDEF(CONFIG_LOG, Log("LOG info will write to disk"));
  Log("Build time: %s, %s", __TIME__, __DATE__);
  printf("Welcome to %s-NEMU!\n", ANSI_FMT(str(__GUEST_ISA__), ANSI_FG_YELLOW ANSI_BG_RED));
  printf("For help, type \"help\"\n");
}

static char *log_file     = NULL;
static char *img_file     = NULL;
static char *diff_so_file = NULL;
static char *elf_file     = NULL;
static char *disasm_trace = NULL;
static int  difftest_port = 1234;

static int parse_args(int argc, char *argv[]) {
  const struct option table[] = {
    {"batch"    , no_argument      , NULL, 'b'},
    {"log"      , required_argument, NULL, 'l'},
    {"elf"      , required_argument, NULL, 'e'},
    {"trac_asm" , required_argument, NULL, 't'},
    {"diff"     , required_argument, NULL, 'd'},
    {"port"     , required_argument, NULL, 'p'},
    {0          , 0                , NULL,  0 },
  };
  int o;

  while ( (o = getopt_long(argc, argv, "-bl:e:t:d:p:", table, NULL)) != -1) {
    switch (o) {
      case 'b': sdb_set_batch_mode(); break;
      case 'p': sscanf(optarg, "%d", &difftest_port); break;
      case 'l': log_file = optarg; break;
      case 'e': elf_file = optarg; break;
      case 't': disasm_trace = optarg; break;
      case 'd': diff_so_file = optarg; break;
      case 1:   img_file = optarg; return 0;
      default:
        printf("Usage: %s [OPTION...] IMAGE [args]\n\n", argv[0]);
        printf("\t-b,--batch              run with batch mode\n");
        printf("\t-l,--log=FILE           output log to FILE\n");
        printf("\t-e,--elf=FILE           parse elf according to FILE\n");
        printf("\t-d,--diff=REF_SO        run DiffTest with reference REF_SO\n");
        printf("\t-p,--port=PORT          run DiffTest with port PORT\n");
        printf("\n");
        exit(0);
    }
  }
  return 0;
}

void load_elf(char *elf_file);
void init_monitor(int argc, char *argv[]) {

  parse_args(argc, argv);

  init_rand();
  IFDEF(CONFIG_LOG,   init_log(log_file));

  init_mem();                         // set a spcace for img
  init_isa();                         // load default deadbeef img and reset GPR
  long img_size = load_img(img_file); // if(img_file) load img to the mem

  IFDEF(CONFIG_TRACE,    init_disasm());
  IFDEF(CONFIG_TRACE,    init_extern_disasm(disasm_trace));
  IFDEF(CONFIG_FTRACE,   load_elf(elf_file));
  IFDEF(CONFIG_DIFFTEST, init_difftest(diff_so_file, img_size, difftest_port));
  IFDEF(CONFIG_DEVICE,   init_device());

  init_sdb();

  welcome();
}
