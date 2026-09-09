ifeq ($(MAKECMDGOALS),)
$(error No target specified. Please specify a phony target like "make build" or "make clean")
endif

TOP=top

VSRCS = $(shell find $(abspath ./vsrc) -name "*.v" -not -path "*/TOP/*")
# note: cpp still not surpport mutiple src and link
SIM_CSRCS = $(shell find $(abspath ./csrc) -name "sim_*.c" -or -name "sim_*.cc" -or -name "sim_*.cpp")
NVB_CSRCS = $(shell find $(abspath ./nvb_src/csrc) -name "nvb_*.c" -or -name "nvb_*.cc" -or -name "nvb_*.cpp")

VERI_OUTPUT = ./veri_output
VERI_OBJ_DIR = $(VERI_OUTPUT)/obj_dir
 
NVB_OUTPUT  = ./nvb_output
NVB_OBJ_DIR = $(NVB_OUTPUT)/obj_dir

##### verilator #####

.PHONY:lint
lint:
	verilator --lint-only $(VSRCS)

.PHONY:verilate
verilate: .stamp.verilate
.stamp.verilate: $(VSRCS) $(SIM_CSRCS)
	@echo
	@echo "### VERILATING ###"
	mkdir -p $(VERI_OBJ_DIR)
	verilator --top-module $(TOP)\
		-Wall --trace-fst --x-assign 0 --x-initial 0\
		-cc $(VSRCS)\
		--exe $(SIM_CSRCS)\
		--Mdir $(VERI_OBJ_DIR)
	@touch .stamp.verilate


.PHONY:build
build: $(VERI_OBJ_DIR)/V$(TOP)
$(VERI_OBJ_DIR)/V$(TOP): .stamp.verilate
	@echo
	@echo "### BUILDING SIM ###"
	bear -- make -C $(VERI_OBJ_DIR) -f V$(TOP).mk V$(TOP)


.PHONY:sim
sim: $(VERI_OBJ_DIR)/V$(TOP)
	@echo
	@echo "### WAVES ###"
	./$(VERI_OBJ_DIR)/V$(TOP)
	gtkwave dump.fst -a gtkwave_setup.gtkw


##### NVB #####
TOPNAME=ysyx_0_top
NXDC_FILES = nvb_src/constr/top.nxdc

INC_PATH ?=

VERILATOR = verilator
VERILATOR_CFLAGS += -MMD --build -cc  \
				-O3 --x-assign 0 --x-initial 0 --noassert


# the excuable file
NVB = $(NVB_OUTPUT)/$(TOP)_nvb


$(shell mkdir -p $(NVB_OUTPUT))

# constraint file
SRC_AUTO_BIND = $(abspath $(NVB_OUTPUT)/auto_bind.cpp)
$(SRC_AUTO_BIND): $(NXDC_FILES)
	python3 $(NVBOARD_HOME)/scripts/auto_pin_bind.py $^ $@

NVB_CSRCS += $(SRC_AUTO_BIND)

# rules for NVBoard
# this include INC_PATH, which include nv.h
include $(NVBOARD_HOME)/scripts/nvboard.mk

# rules for verilator
INCFLAGS = $(addprefix -I, $(INC_PATH))
CXXFLAGS += $(INCFLAGS) -DTOP_NAME="\"V$(TOPNAME)\""

$(NVB): $(VSRCS) $(NVB_CSRCS) $(NVBOARD_ARCHIVE)
	@rm -rf $(NVB_OBJ_DIR)
	bear -- $(VERILATOR) $(VERILATOR_CFLAGS) \
		--top-module $(TOP) $^ \
		$(addprefix -CFLAGS , $(CXXFLAGS)) $(addprefix -LDFLAGS , $(LDFLAGS)) \
		--Mdir $(NVB_OBJ_DIR) --exe -o $(abspath $(NVB))

.PHONY: nvb
nvb: $(NVB)
	@$^
.PHONY: nvbrun
nvbrun: $(NVB)
	./$(NVB)


# -=-=-=-=-=-=-= yosys sta -=-=---=-=-=-==-=-=-=-=

# get current path
PROJ_PATH = $(shell pwd)
SHELL := /bin/bash

# mk build dir
O ?= $(PROJ_PATH)/result
RESULT_DIR = $(O)/$(DESIGN)-$(CLK_FREQ_MHZ)MHz

# DESIGN name: there must be a module in this name
DESIGN ?= top

# src form original yosys-sta dir
SDC_FILE ?= $(YOSYS_STA_HOME)/scripts/default.sdc
SCRIPT_DIR = $(YOSYS_STA_HOME)/scripts
# verilog src
# RTL_FILES ?= $(shell find $(PROJ_PATH)/vsrc -name "*.v")
RTL_FILES = $(shell find $(abspath ./vsrc) -name "*.v" -not -path "*/TOP/*")

# netlist setting
export CLK_FREQ_MHZ ?= 500
export CLK_PORT_NAME ?= clk
PDK = icsprout55

# target netlist
NETLIST_SYN_V   = $(RESULT_DIR)/$(DESIGN).netlist.v
# target sta
TIMING_RPT = $(RESULT_DIR)/$(DESIGN).rpt

# soft link to the pdk files in yosys-sta dir
# i dont want to download anymore
link_pdk:
	@if [ ! -d "pdk" ]; then \
		ln -s $(YOSYS_STA_HOME)/pdk pdk; \
	fi

.PHONY: syn
syn: link_pdk $(NETLIST_SYN_V)
$(NETLIST_SYN_V): $(RTL_FILES) $(SCRIPT_DIR)/yosys.tcl
	mkdir -p $(@D)
	echo tcl $(SCRIPT_DIR)/yosys.tcl $(DESIGN) $(PDK) \"$(RTL_FILES)\" $@ | yosys -g -l $(@D)/yosys.log -s -

.PHONY: sta
sta: link_pdk $(TIMING_RPT)
$(TIMING_RPT): $(SCRIPT_DIR)/sta.tcl $(SDC_FILE) $(NETLIST_SYN_V)
	set -o pipefail && $(YOSYS_STA_HOME)/bin/iEDA -script $^ $(DESIGN) $(PDK) 2>&1 | tee $(RESULT_DIR)/sta.log




.PHONY: clean
clean:
	rm -rf .stamp.*;
	rm -rf dump.fst
	rm -rf $(VERI_OUTPUT)
	rm -rf $(NVB_OUTPUT)
	rm -rf result

