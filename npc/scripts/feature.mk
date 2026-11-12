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


# MINI-GDBSTUB==================

STUB_PATH   = $(MINI_STUB_HOME)
LIBGDBSTUB  = $(STUB_PATH)/build/libgdbstub.a

$(LIBGDBSTUB):
	$(MAKE) -s -C $(STUB_PATH)
SIM_CSRCS_LIBS += $(LIBGDBSTUB)

# MINI-GDBSTUB===============END
