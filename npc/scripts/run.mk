include $(SUB_MK_DIR)/build.mk
include $(SUB_MK_DIR)/feature.mk

# var from cmd
IMAGE :=
ELF   :=
LOG   :=
ARGS += -i $(IMAGE) -l $(LOG)

ifeq ($(BATCH), y)
ARGS += -b
endif

GDBSTUB_COMM = 127.0.0.1:1234
ifeq ($(GDB), y)
ARGS += -g $(GDBSTUB_COMM)
endif


.PHONY:run
run: $(BINARY) $(DIFF_REF_SO)
	$(info $(RED)running...$(RESET))
	$(info $(YELLOW) args is $(ARGS) $(RESET))
	$(BINARY) $(ARGS)

RISCV_GDB = gdb-multiarch
run-remote-gdb: $(ELF)
	$(RISCV_GDB) \
		-ex "file $(ELF)" \
		-ex "set osabi none" \
		-ex "set debug remote 1" \
		-ex "target remote $(GDBSTUB_COMM)"

# NOTE: this is for npc cpp debugging not guest-program
gdb: $(BINARY) $(DIFF_REF_SO)
	$(info $(RED)debugging...$(RESET))
	gdb -s $(BINARY) --args $(BINARY) $(ARGS)

wave:
	$(info $(RED)showing wave...$(RESET))
	@gtkwave dump.fst -a gtkwave_setup.gtkw

