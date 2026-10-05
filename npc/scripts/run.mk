include $(SUB_MK_DIR)/build.mk
include $(SUB_MK_DIR)/tools.mk

# var from cmd
IMAGE :=
ELF   :=
LOG   :=
ifeq ($(CONFIG_VALGRIND), y)
is_valgrind = valgrind --
endif

ARGS += -i $(IMAGE) -e $(ELF) -l $(LOG)


.PHONY:run
run: $(BINARY) $(DIFF_REF_SO)
	$(info $(RED)running...$(RESET))
	$(is_valgrind) $(BINARY) $(ARGS)

gdb: $(BINARY) $(DIFF_REF_SO)
	gdb -s $(BINARY) --args $(BINARY) $(ARGS)

wave:
	$(info $(RED)showing wave...$(RESET))
	@gtkwave dump.fst -a gtkwave_setup.gtkw

.PHONY: clean
clean:
	rm -rf dump.fst
	rm -rf $(VERI_OUTPUT)

