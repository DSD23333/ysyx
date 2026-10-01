
# setting proj dir info
TOP=top
BINARY=$(VERI_OUTPUT)/V$(TOP)

VSRCS = $(shell find $(WORK_DIR)/vsrc -name "*.v")
SIM_CSRCS   += $(shell find $(WORK_DIR)/csrc      -name "*.c" -or -name "*.cpp")
SIM_CSRCS_INCLUDE      = $(WORK_DIR)/include


.PHONY:lint
lint:
	$(info $(RED)lint only...$(RESET))
	$(foreach i, $(VSRCS), $(info $(notdir $(i))))
	@verilator --lint-only $(VSRCS)

verilate: $(VSRCS) $(SIM_CSRCS)
	$(info $(RED)verilate...$(RESET))
	@mkdir -p $(VERI_OUTPUT)
	@verilator --top-module $(TOP)\
		-Wall --trace-fst --x-assign 0 --x-initial 0\
		-CFLAGS "-g -I $(SIM_CSRCS_INCLUDE)" \
		-cc $(VSRCS)\
		--exe $(SIM_CSRCS)\
		--Mdir $(VERI_OUTPUT)


$(BINARY): verilate
	$(info $(RED)building final cpp executbale file...$(RESET))
	@bear -- make -C $(VERI_OUTPUT) -f V$(TOP).mk V$(TOP)
