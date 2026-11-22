# this include the trace system for git_commit
-include $(NEMU_HOME)/../Makefile
compile_git:
	$(call git_commit, "compile NEMU")
$(BINARY):: compile_git

include $(NEMU_HOME)/tools/feature.mk
include $(NEMU_HOME)/scripts/build.mk

# Some convenient rules
# this ARGS is sent to main
override ARGS ?= --log=$(BUILD_DIR)/nemu-log.txt
override ARGS += $(ARGS_DIFF)

#NOTE: plz call run-env in kernel side Makefile to avoid threads problem
run-env: $(BINARY) $(DIFF_REF_SO)

# var from cmd
IMAGE :=
ELF   :=
LOG   :=
B     :=
ARGS += -i $(IMAGE) -l $(LOG)

ifeq ($(B), y)
ARGS += -b
endif

run: $(BINARY) $(DIFF_REF_SO)
	$(call git_commit, "run NEMU")
	@$(BINARY) $(ARGS)

run-with-gdb: $(BINARY) $(DIFF_REF_SO) $(ELF)
	@tmux split-window -v \
		' \
		$(RISCV_GDB) \
		-ex "file $(ELF)" \
		-ex "set osabi none" \
		-ex "set debug remote 1" \
		-ex "target remote $(GDBSTUB_COMM)" \
		-ex "source $(NEMU_HOME)/src/monitor/gdb/snapshot.gdb" \
		'
	@$(BINARY) $(ARGS)

gdb: run-env
	$(call git_commit, "gdb NEMU")
	gdb -s $(BINARY) --args $(NEMU_EXEC)

clean-tools = $(dir $(shell find ./tools -maxdepth 2 -mindepth 2 -name "Makefile"))
$(clean-tools):
	-@$(MAKE) -s -C $@ clean
clean-tools: $(clean-tools)
clean-all: clean distclean clean-tools

.PHONY: run gdb run-env clean-tools clean-all $(clean-tools)
