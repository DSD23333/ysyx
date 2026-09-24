ifeq ($(MAKECMDGOALS),)
$(error No target specified. Please specify a target like "make build" or "make clean")
endif

-include ~/script/make/color.mk

# make var from cmd
IMAGE :=
VALGRIND :=
ifeq ($(VALGRIND), y)
is_valgrind = valgrind --
endif



TOP=top
WORKDIR = $(shell pwd)

VSRCS = $(shell find $(WORKDIR)/vsrc -name "*.v")
SIM_CSRCS_CPP   += $(shell find $(WORKDIR)/csrc      -name "*.c" -or -name "*.cpp")
SIM_CSRCS_CPP   += $(shell find $(WORKDIR)/csrc-tool -name "*.c" -or -name "*.cpp")
SIM_CSRCS_INCLUDE      = $(WORKDIR)/csrc/include
SIM_CSRCS_TOOL_INCLUDE = $(WORKDIR)/csrc-tool/include


VERI_OUTPUT = $(WORKDIR)/veri_output

.PHONY:lint
lint:
	$(info $(RED)lint only...$(RESET))
	$(foreach i, $(VSRCS), $(info $(notdir $(i))))
	@verilator --lint-only $(VSRCS)

.PHONY:verilate
verilate: $(VSRCS) $(SIM_CSRCS)
	$(info $(RED)verilate...$(RESET))
	@mkdir -p $(VERI_OUTPUT)
	@verilator --top-module $(TOP)\
		-Wall --trace-fst --x-assign 0 --x-initial 0\
		-CFLAGS "-g -I $(SIM_CSRCS_INCLUDE) -I $(SIM_CSRCS_TOOL_INCLUDE)" \
		-cc $(VSRCS)\
		--exe $(SIM_CSRCS_CPP)\
		--Mdir $(VERI_OUTPUT)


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

