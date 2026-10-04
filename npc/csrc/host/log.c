#include <common.h>

FILE *log_fp = NULL;

void load_log(char *log_file) {
  log_fp = stdout;
  if (log_file != NULL) {
    FILE *fp = fopen(log_file, "w");
    Assert(fp, "Can not open '%s'", log_file);
    log_fp = fp;
  }
  Log("load log [%s] done", log_file ? log_file : "stdout");
}
