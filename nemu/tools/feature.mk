#difftest
ifdef CONFIG_DIFFTEST

DIFF_REF_PATH = $(NEMU_HOME)/$(call remove_quote,$(CONFIG_DIFFTEST_REF_PATH))
DIFF_REF_SO   = $(DIFF_REF_PATH)/build/$(GUEST_ISA)-$(call remove_quote,$(CONFIG_DIFFTEST_REF_NAME))-so
MKFLAGS       = GUEST_ISA=$(GUEST_ISA) SHARE=1 ENGINE=interpreter
ARGS         += --diff=$(DIFF_REF_SO)

ifndef CONFIG_DIFFTEST_REF_NEMU
$(DIFF_REF_SO):
	$(MAKE) -s -C $(DIFF_REF_PATH) $(MKFLAGS)
endif

.PHONY: $(DIFF_REF_SO)
endif

# mini-gdbstub
STUB_PATH  = $(MINI_STUB_HOME)
LIBGDBSTUB = $(STUB_PATH)/build/libgdbstub.a

$(LIBGDBSTUB):
	$(MAKE) -s -C $(STUB_PATH)

INC_PATH += $(STUB_PATH)/include
LIBS     += $(LIBGDBSTUB)
