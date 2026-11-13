
# setting proj dir info
TOP=top
VERI_OUTPUT = $(WORK_DIR)/veri_output
BINARY=$(VERI_OUTPUT)/V$(TOP)


# find scr
VSRCS = $(shell find $(WORK_DIR)/vsrc -name "*.v" -o -name "*.sv")

SIM_CSRCS             += $(shell find $(WORK_DIR)/src -name "*.c" -or -name "*.cpp")
SIM_CSRCS_INCLUDE     += -I $(WORK_DIR)/include
SIM_CSRCS_INCLUDE     += -I $(NPC_HOME)/src/rv/include
SIM_CSRCS_INCLUDE     += -I $(MINI_STUB_HOME)/include

# decide lib and flag
SIM_CSRCS_LIBS        += -lreadline
ifdef CONFIG_DEVICE
SIM_CSRCS_LIBS        += $(shell sdl2-config --libs)
endif

OUTPUT_D = $(shell find $(VERI_OUTPUT)/*.d)
-include $(OUTPUT_D)

# just check verilog code
.PHONY:lint
lint:
	$(info $(RED)lint only...$(RESET))
	$(foreach i, $(VSRCS), $(info $(notdir $(i))))
	@verilator --lint-only $(VSRCS) -I$(WORK_DIR)/vinc



# gen cpp makefile
.PHONY: verilate
verilate: $(VSRCS) $(SIM_CSRCS)
	$(info $(RED)verilate...$(RESET))
	@mkdir -p $(VERI_OUTPUT)
	@verilator \
		--top-module $(TOP)\
		-Wall --trace-fst --x-assign 0 --x-initial 0\
		-cc $(VSRCS)\
		-I$(WORK_DIR)/vinc\
		--Mdir $(VERI_OUTPUT) \
		-CFLAGS "-O3 -g $(SIM_CSRCS_INCLUDE) $(SIM_CFLAGS) -Wno-write-strings" \
		-LDFLAGS "$(SIM_CSRCS_LIBS)" \
		--exe $(SIM_CSRCS)



# execute the cpp makefile to gen executbale one
$(BINARY): verilate $(SIM_CSRCS_LIBS)
	$(info $(RED)building final cpp executbale file...$(RESET))
	@bear --append -- make -C $(VERI_OUTPUT) -f V$(TOP).mk V$(TOP)



.DEFAULT_GOAL = app
app: $(BINARY)

.PHONY: clean
clean:
	rm -rf dump.fst
	rm -rf $(VERI_OUTPUT)
	rm -rf $(WORK_DIR)/compile_commands.json

