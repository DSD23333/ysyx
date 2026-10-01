include $(SUB_MK_DIR)/build.mk

# var from cmd
IMAGE :=
ifeq ($(CONFIG_VALGRIND), y)
is_valgrind = valgrind --
endif


.PHONY:sim
sim: $(BINARY)
	$(info $(RED)running...$(RESET))
	$(is_valgrind) $(BINARY) $(IMAGE)

wave:
	$(info $(RED)showing wave...$(RESET))
	@gtkwave dump.fst -a gtkwave_setup.gtkw

.PHONY: clean
clean:
	rm -rf dump.fst
	rm -rf $(VERI_OUTPUT)

