-include $(NEMU_HOME)/../Makefile
compile_git:
	$(call git_commit, "compile NEMU")
$(BINARY):: compile_git

# it is awful to care about the def order :(
include $(NEMU_HOME)/scripts/build.mk

#NOTE: plz call run-env in kernel side Makefile to avoid threads problem
run-prepare: $(BINARY) $(DIFF_REF_SO)

# var from cmd
IMAGE :=
ELF   :=
LOG   :=
B     :=
GDB   :=
ARGS += -i $(IMAGE) -l $(LOG)

ifeq ($(B), y)
ARGS += -b
endif

# run: $(BINARY) $(DIFF_REF_SO)
run: $(BINARY)
	$(call git_commit, "run NEMU")
	@$(BINARY) $(ARGS)

GDBSTUB_COMM = 127.0.0.1:1234
RISCV_GDB = gdb-multiarch
ifeq ($(GDB), y)
	ARGS += -g $(GDBSTUB_COMM)
endif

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

# clean task
clean-tools = $(dir $(shell find ./tools -maxdepth 2 -mindepth 2 -name "Makefile"))
$(clean-tools):
	-@$(MAKE) -s -C $@ clean
clean-tools: $(clean-tools)
clean-all: clean distclean clean-tools

.PHONY: run gdb run-env clean-tools clean-all $(clean-tools)
