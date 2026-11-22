AM_SRCS := platform/nemu/trm.c \
           platform/nemu/ioe/ioe.c \
           platform/nemu/ioe/timer.c \
           platform/nemu/ioe/input.c \
           platform/nemu/ioe/gpu.c \
           platform/nemu/ioe/audio.c \
           platform/nemu/ioe/disk.c \
           platform/nemu/mpe.c

CFLAGS    += -fdata-sections -ffunction-sections
CFLAGS    += -I$(AM_HOME)/am/src/platform/nemu/include
LDSCRIPTS += $(AM_HOME)/scripts/linker.ld
#NOTE: define symbol: def _pmem_start symbol as 0x8000 0000
LDFLAGS   += --defsym=_pmem_start=0x80000000 --defsym=_entry_offset=0x0
LDFLAGS   += --gc-sections -e _start

MAINARGS_MAX_LEN = 64
MAINARGS_PLACEHOLDER = the_insert-arg_rule_in_Makefile_will_insert_mainargs_here
CFLAGS += -DMAINARGS_MAX_LEN=$(MAINARGS_MAX_LEN) -DMAINARGS_PLACEHOLDER=$(MAINARGS_PLACEHOLDER)

# this pass the arg to the bin file
insert-arg: image
	@python3 $(AM_HOME)/tools/insert-arg.py $(IMAGE).bin $(MAINARGS_MAX_LEN) $(MAINARGS_PLACEHOLDER) "$(mainargs)"

image: image-dep
	@$(OBJDUMP) -d $(IMAGE).elf > $(IMAGE).txt
	$(info $(RED)+ OBJCOPY -> $(IMAGE_REL).bin$(RESET))
	@$(OBJCOPY) -S --set-section-flags .bss=alloc,contents -O binary $(IMAGE).elf $(IMAGE).bin

# NOTE: nemu run logic
NEMU_MAKE_TASK = run
ifeq ($(GDB), y)
CFLAGS += -g
NEMU_MAKE_TASK = run-with-gdb
endif

run: insert-arg
	echo $(IMAGE)
	$(MAKE) -C $(NEMU_HOME) \
		$(NEMU_MAKE_TASK) \
		IMAGE=$(abspath $(IMAGE).bin) \
		ELF=$(abspath $(IMAGE).elf) \
		LOG=$(shell dirname $(IMAGE).elf)/$(NAME)-nemu-log.txt \
		B=$(B) \
		GDB=$(GDB)

gdb: insert-arg
	$(MAKE) -C $(NEMU_HOME) ISA=$(ISA) gdb ARGS="$(NEMUFLAGS)" IMG=$(IMAGE).bin

.PHONY: insert-arg
