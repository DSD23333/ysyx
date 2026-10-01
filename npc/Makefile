ifeq ($(MAKECMDGOALS),)
$(error No target specified. Please specify a target like "make build" or "make clean")
endif


# var from cmd
IMAGE :=
VALGRIND :=
ifeq ($(VALGRIND), y)
is_valgrind = valgrind --
endif


# setting proj dir info
TOP=top
WORKDIR = $(shell pwd)
SUB_MK_DIR = $(WORKDIR)/scripts
-include $(WORKDIR)/tools/color.mk
-include $(SUB_MK_DIR)/config.mk

VSRCS = $(shell find $(WORKDIR)/vsrc -name "*.v")
SIM_CSRCS   += $(shell find $(WORKDIR)/csrc      -name "*.c" -or -name "*.cpp")
SIM_CSRCS_INCLUDE      = $(WORKDIR)/include


VERI_OUTPUT = $(WORKDIR)/veri_output

.PHONY:lint
lint:
	$(info $(RED)lint only...$(RESET))
	$(foreach i, $(VSRCS), $(info $(notdir $(i))))
	@verilator --lint-only $(VSRCS)

# TODO: make verilate silence when building final executbale file
.PHONY:verilate
verilate: $(VSRCS) $(SIM_CSRCS)
	$(info $(RED)verilate...$(RESET))
	@mkdir -p $(VERI_OUTPUT)
	@verilator --top-module $(TOP)\
		-Wall --trace-fst --x-assign 0 --x-initial 0\
		-CFLAGS "-g -I $(SIM_CSRCS_INCLUDE)" \
		-cc $(VSRCS)\
		--exe $(SIM_CSRCS)\
		--Mdir $(VERI_OUTPUT)


# TODO: why bear is useless
.PHONY:build
build: verilate
	$(info $(RED)building final cpp executbale file...$(RESET))
	@bear -- make -C $(VERI_OUTPUT) -f V$(TOP).mk V$(TOP)


.PHONY:sim
sim: build
	$(info $(RED)running...$(RESET))

	$(is_valgrind) $(VERI_OUTPUT)/V$(TOP) $(IMAGE)

wave:
	$(info $(RED)showing wave...$(RESET))
	@gtkwave dump.fst -a gtkwave_setup.gtkw

.PHONY: clean
clean:
	rm -rf dump.fst
	rm -rf $(VERI_OUTPUT)

