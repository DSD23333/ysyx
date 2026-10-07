
# DISASM ========================
LIBCAPSTONE        = $(WORK_DIR)/tools/capstone/repo/libcapstone.so.5
SIM_CSRCS_INCLUDE += -I $(WORK_DIR)/tools/capstone/repo/include
SIM_CSRCS_LIBS    += -ldl
csrc/host/disasm.c: $(LIBCAPSTONE)
$(LIBCAPSTONE):
	$(MAKE) -C $(WORK_DIR)/tools/capstone
# DISASM =====================END




# DIFFTEST ========================
ifdef CONFIG_DIFFTEST
DIFF_REF_PATH   = $(NEMU_HOME)
DIFF_REF_SO     = $(DIFF_REF_PATH)/build/riscv*-so
ARGS            += -d $(DIFF_REF_SO)
SIM_CSRCS_LIBS  += -ldl

# $(DIFF_REF_SO):
# 	$(MAKE) -s -C $(DIFF_REF_PATH) app SHARE=1
# .PHONY: $(DIFF_REF_SO)
endif
# DIFFTEST =====================END

