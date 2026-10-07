ifeq ($(MAKECMDGOALS),)
$(error No target specified. Please specify a target like "make build" or "make clean")
endif

WORK_DIR   = $(shell pwd)
SUB_MK_DIR = $(WORK_DIR)/scripts

-include $(WORK_DIR)/include/config/auto.conf
-include $(WORK_DIR)/include/config/auto.conf.cmd
remove_quote = $(patsubst "%",%,$(1))
# NOTE: extract macro form conf for Makefile
GUEST_ISA ?= $(call remove_quote,$(CONFIG_ISA))
SIM_CFLAGS    += -D__GUEST_ISA__=$(GUEST_ISA)

-include $(SUB_MK_DIR)/config.mk
-include $(SUB_MK_DIR)/run.mk
-include $(WORK_DIR)/tools/color.mk

# for compile and build
VERI_OUTPUT = $(WORK_DIR)/veri_output
