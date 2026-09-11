ifeq ($(MAKECMDGOALS),)
$(error No target specified. Please specify a target like "make build" or "make clean")
endif

-include ~/script/make/color.mk

TOP=top
WORKDIR = $(shell pwd)

VSRCS = $(shell find $(WORKDIR)/vsrc -name "*.v")
SIM_CSRCS = $(shell find $(WORKDIR)/csrc -name "sim_*.c" -or -name "sim_*.cc" -or -name "sim_*.cpp")

VERI_OUTPUT = ./veri_output
VERI_OBJ_DIR = $(VERI_OUTPUT)/obj_dir

.PHONY:lint
lint:
	$(info $(RED)lint only...$(RESET))
	$(foreach i, $(VSRCS), $(info $(notdir $(i))))
	@verilator --lint-only $(VSRCS)

.PHONY:verilate
verilate: $(VSRCS) $(SIM_CSRCS)
	$(info $(RED)verilate...$(RESET))
	@mkdir -p $(VERI_OBJ_DIR)
	@verilator --top-module $(TOP)\
		-Wall --trace-fst --x-assign 0 --x-initial 0\
		-CFLAGS "-g" \
		-cc $(VSRCS)\
		--exe $(SIM_CSRCS)\
		--Mdir $(VERI_OBJ_DIR)


.PHONY:build
build: verilate
	$(info $(RED)building final cpp executbale file...$(RESET))
	@bear -- make -C $(VERI_OBJ_DIR) -f V$(TOP).mk V$(TOP)


.PHONY:sim
sim: $(VERI_OBJ_DIR)/V$(TOP)
	@echo "### RUNNING ###"
	./$(VERI_OBJ_DIR)/V$(TOP)
	@echo "### WAVES ###"
	@gtkwave dump.fst -a gtkwave_setup.gtkw



.PHONY: clean
clean:
	rm -rf dump.fst
	rm -rf $(VERI_OUTPUT)

