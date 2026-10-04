#include <common.h>
#include <getopt.h>

static void welcome() {
    Log("welcome to NPC");
}
static char *log_file = NULL;
static char *img_file = NULL;
static char *elf_file = NULL;
void load_log(char *filename);
void load_img(char *filename);
void load_elf(char *filename);

void init_sdb();


static int parse_args(int argc, char *argv[]) {
  const struct option table[] = {
    {"log"      , required_argument, NULL, 'l'},
    {"elf"      , required_argument, NULL, 'e'},
    {0          , 0                , NULL,  0 },
  };
  int o;

  while ( (o = getopt_long(argc, argv, "-l:-i:-e:", table, NULL)) != -1) {
    switch (o) {
      case 'l': log_file = optarg; break;
      case 'i': img_file = optarg; break;
      case 'e': elf_file = optarg; break;
      default:
        printf("Usage: %s [OPTION...] IMAGE [args]\n\n", argv[0]);
        printf("\t-l,--log=FILE           log target input\n");
        printf("\t-e,--elf=FILE           elf target input\n");
        printf("\n");
        exit(0);
    }
  }
  return 0;
}

void init_monitor(int argc, char *argv[]) {

  parse_args(argc, argv);

  load_log(log_file);
  load_img(img_file);
  load_elf(elf_file);

  init_sdb();
  welcome();
}
