# setting proj dir info
TOP=top
BINARY=$(VERI_OUTPUT)/V$(TOP)

VSRCS = $(shell find $(WORK_DIR)/vsrc -name "*.v" -o -name "*.sv")

SIM_CSRCS             += $(shell find $(WORK_DIR)/src -name "*.c" -or -name "*.cpp")
SIM_CSRCS_INCLUDE     += -I $(WORK_DIR)/include
SIM_CSRCS_INCLUDE     += -I $(NPC_HOME)/src/isa/$(GUEST_ISA)/include
SIM_CSRCS_LIBS        += -lreadline
ifdef CONFIG_DEVICE
SIM_CSRCS_LIBS        += $(shell sdl2-config --libs)
endif
SIM_CFLAGS            +=

.PHONY:lint
lint:
	$(info $(RED)lint only...$(RESET))
	$(foreach i, $(VSRCS), $(info $(notdir $(i))))
	@verilator --lint-only $(VSRCS) -I$(WORK_DIR)/vinc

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


.DEFAULT_GOAL = app
app: $(BINARY)

$(BINARY): verilate
	$(info $(RED)building final cpp executbale file...$(RESET))
	@bear --append -- make -C $(VERI_OUTPUT) -f V$(TOP).mk V$(TOP)
