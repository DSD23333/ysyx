#include <dlfcn.h>
#include <common.h>
#include <memory/mem.h>

enum { DIFFTEST_TO_DUT, DIFFTEST_TO_REF };

typedef void (*my_memcpy_t)    (uint32_t addr, void *buf, size_t n, bool direction);
typedef void (*my_regcpy_t)    (void *dut, bool direction);
typedef void (*my_exec_t)      (uint64_t n);
typedef void (*my_raise_intr_t)(uint64_t NO);
typedef void (*my_init)        (int);

my_memcpy_t     ref_difftest_memcpy     = NULL;
my_regcpy_t     ref_difftest_regcpy     = NULL;
my_exec_t       ref_difftest_exec       = NULL;
my_raise_intr_t ref_difftest_raise_intr = NULL;

void init_difftest(char *ref_so_file, long img_size, int port) {
  assert(ref_so_file != NULL);

  void *handle;
  handle = dlopen(ref_so_file, RTLD_LAZY);
  assert(handle);

  ref_difftest_memcpy = (my_memcpy_t)dlsym(handle, "difftest_memcpy");
  assert(ref_difftest_memcpy);

  ref_difftest_regcpy = (my_regcpy_t)dlsym(handle, "difftest_regcpy");
  assert(ref_difftest_regcpy);

  ref_difftest_exec = (my_exec_t)dlsym(handle, "difftest_exec");
  assert(ref_difftest_exec);

  ref_difftest_raise_intr = (my_raise_intr_t)dlsym(handle, "difftest_raise_intr");
  assert(ref_difftest_raise_intr);

  void (*ref_difftest_init)(int) = (my_init)dlsym(handle, "difftest_init");
  assert(ref_difftest_init);

  Log("Differential testing: %s", GREEN "ON" RESET);
  Log("The result of every instruction will be compared with %s. "
      "This will help you a lot for debugging, but also significantly reduce the performance. "
      "If it is not necessary, you can turn it off in menuconfig.", ref_so_file);

  ref_difftest_init(port);
  ref_difftest_memcpy(CONFIG_MEM_START, guest_to_host(CONFIG_MEM_START), img_size, DIFFTEST_TO_REF);
  extern CPU_state cpu_state;
  ref_difftest_regcpy(&cpu_state, DIFFTEST_TO_REF);
}
