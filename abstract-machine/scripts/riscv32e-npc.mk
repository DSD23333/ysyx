include $(AM_HOME)/scripts/isa/riscv.mk
include $(AM_HOME)/scripts/platform/npc.mk

CFLAGS  += -DISA_H=\"riscv/riscv.h\"

COMMON_CFLAGS += -march=rv32e_zicsr -mabi=ilp32e  # overwrite
LDFLAGS       += -melf32lriscv                    # overwrite

AM_SRCS += riscv/npc/libgcc/div.S \
           riscv/npc/libgcc/muldi3.S \
           riscv/npc/libgcc/multi3.c \
           riscv/npc/libgcc/ashldi3.c \
           riscv/npc/libgcc/unused.c

# TODO: test me!
INC_PATH += $(WORK_DIR)/src/riscv/npc/libgcc

AM_SRCS += riscv/npc/cte.c \
		   riscv/npc/start.S \
		   riscv/npc/trap.S \
           riscv/npc/vme.c

# AM_SRCS += riscv/npc/cte.c \
# 		   riscv/npc/start.S \
# 		   riscv/npc/trap.S \
#            platform/dummy/vme.c \
#            platform/dummy/mpe.c
#
# # NOTE: we still use dummy/vme and mpe ???

