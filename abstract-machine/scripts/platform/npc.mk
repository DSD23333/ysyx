AM_SRCS := platform/npc/trm.c \
           platform/npc/ioe/ioe.c \
           platform/npc/ioe/timer.c \
           platform/npc/ioe/input.c \
           platform/npc/ioe/gpu.c \
           platform/npc/ioe/audio.c \
           platform/npc/mpe.c

CFLAGS    += -fdata-sections -ffunction-sections
CFLAGS    += -I$(AM_HOME)/am/src/platform/npc/include

LDSCRIPTS += $(AM_HOME)/scripts/linker.ld
LDFLAGS   += --defsym=_pmem_start=0x80000000 --defsym=_entry_offset=0x0
LDFLAGS   += --gc-sections -e _start

MAINARGS_MAX_LEN = 64
MAINARGS_PLACEHOLDER = the_insert-arg_rule_in_Makefile_will_insert_mainargs_here
CFLAGS += -DMAINARGS_MAX_LEN=$(MAINARGS_MAX_LEN) -DMAINARGS_PLACEHOLDER=$(MAINARGS_PLACEHOLDER)

insert-arg: image
	@python3 $(AM_HOME)/tools/insert-arg.py $(IMAGE).bin $(MAINARGS_MAX_LEN) $(MAINARGS_PLACEHOLDER) "$(mainargs)"

image: image-dep
	@$(OBJDUMP) -d $(IMAGE).elf > $(IMAGE).txt
	@python3 $(AM_HOME)/tools/trace_disasm.py $(IMAGE).txt $(IMAGE).trace
	@echo + OBJCOPY "->" $(IMAGE_REL).bin
	@$(OBJCOPY) -S --set-section-flags .bss=alloc,contents -O binary $(IMAGE).elf $(IMAGE).bin




# NOTE: npc run logic
NPC_MAKE_TASK = run
ifeq ($(GDB), y)
	CFLAGS += -g
	NPC_MAKE_TASK = run-with-gdb
endif

# NOTE: ELF file is for gdb
run: insert-arg 
	$(MAKE) \
		-C $(NPC_HOME) \
		$(NPC_MAKE_TASK) \
		IMAGE=$(abspath $(IMAGE).bin) \
		ELF=$(abspath $(IMAGE).elf) \
		LOG=$(shell dirname $(IMAGE).elf)/$(NAME)-npc-log.txt \
		BATCH=$(BATCH) \
		GDB=$(GDB)

gdb: insert-arg
	$(MAKE) \
	-C $(NPC_HOME) \
	gdb \
	IMAGE=$(abspath $(IMAGE).bin) \
	ELF=$(abspath $(IMAGE).elf) \
	LOG=$(shell dirname $(IMAGE).elf)/$(NAME)-npc-log.txt

.PHONY: insert-arg
