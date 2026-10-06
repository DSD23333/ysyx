#include <generated/autoconf.h>
#include <macro.h>
#include <stdint.h>

typedef struct {
  uint32_t gpr[MUXDEF(CONFIG_RVE, 16, 32)];
  uint32_t pc;
} CPU_state;
