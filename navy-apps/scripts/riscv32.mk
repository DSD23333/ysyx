include $(NAVY_HOME)/scripts/riscv/common.mk

# NOTE: if u want to run nanos on npc use this
CFLAGS  += -march=rv32i_zicsr -mabi=ilp32  #overwrite

# CFLAGS  += -march=rv32g -mabi=ilp32  #overwrite

LDFLAGS += -melf32lriscv
