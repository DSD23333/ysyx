ifeq ($(MAKECMDGOALS),)
$(error No target specified. Please specify a target like "make build" or "make clean")
endif

-include ~/script/make/color.mk

TOP=top
WORKDIR = $(shell pwd)

VSRCS = $(shell find $(WORKDIR)/vsrc -name "*.v")
SIM_CSRCS = $(shell find $(WORKDIR)/csrc -name "*.c" -or -name "*.cpp")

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
		-CFLAGS "-g" \
		-cc $(VSRCS)\
		--exe $(SIM_CSRCS)\
		--Mdir $(VERI_OUTPUT)


.PHONY:build
build: verilate
	$(info $(RED)building final cpp executbale file...$(RESET))
	@bear -- make -C $(VERI_OUTPUT) -f V$(TOP).mk V$(TOP)


.PHONY:sim
sim: build
	$(info $(RED)running...$(RESET))
	$(VERI_OUTPUT)/V$(TOP)
	@gtkwave dump.fst -a gtkwave_setup.gtkw



.PHONY: clean
clean:
	rm -rf dump.fst
	rm -rf $(VERI_OUTPUT)

