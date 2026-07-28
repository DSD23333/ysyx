
# check the path
ifneq ($(words $(CURDIR)),1)
  $(error Unsupported: GNU Make cannot build in directories containing spaces, build elsewhere: '$(CURDIR)')
endif

# we will go the 1st if branch since we do make install
ifeq ($(VERILATOR_ROOT),)
  VERILATOR = verilator
  VERILATOR_COVERAGE = verilator_coverage
else
  export VERILATOR_ROOT
  VERILATOR = $(VERILATOR_ROOT)/bin/verilator
  VERILATOR_COVERAGE = $(VERILATOR_ROOT)/bin/verilator_coverage
endif


# Generate C++ in executable form
VERILATOR_FLAGS += -cc --exe

# Generate makefile dependencies (not shown as complicates the Makefile)
#VERILATOR_FLAGS += -MMD

# Optimize
VERILATOR_FLAGS += -x-assign fast

# Warn abount lint issues; may not want this on less solid designs
# VERILATOR_FLAGS += -Wall

# Make waveforms 
VERILATOR_FLAGS += --trace-fst

# Check SystemVerilog assertions
VERILATOR_FLAGS += --assert

# Generate coverage analysis
VERILATOR_FLAGS += --coverage

# Run Verilator in debug mode
#VERILATOR_FLAGS += --debug

# Add this trace to get a backtrace in gdb
#VERILATOR_FLAGS += --gdbbt

# add build automatically
VERILATOR_FLAGS += --build

CSRC=$(wildcard csrc/**/*.cpp csrc/*.cpp) # debug: c->cpp -_-!
VSRC=$(wildcard vsrc/**/*.v vsrc/*.v)

# Input files for Verilator
VERILATOR_INPUT = $(CSRC) $(VSRC)



all: default

default:
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!

	@echo "-- VERILATE  & BUILD----------------"
	$(VERILATOR) $(VERILATOR_FLAGS) $(VERILATOR_INPUT)
	@echo
	# @echo "-- BUILD -------------------"
	# To compile, we can either
	# 1. Pass --build to Verilator by editing VERILATOR_FLAGS above.
	# 2. Or, run the make rules Verilator does:
	# $(MAKE) -j -C obj_dir -f Vtop.mk
	# 3. Or, call a submakefile where we can override the rules ourselves:
	# $(MAKE) -j -C obj_dir -f ../Makefile_obj

	@echo
	@echo "-- RUN ---------------------"
	@rm -rf logs
	@mkdir -p logs
	obj_dir/Vtop +trace

	@echo
	@echo "-- COVERAGE ----------------"
	@rm -rf logs/annotated
	$(VERILATOR_COVERAGE) --annotate logs/annotated logs/coverage.dat

	@echo
	@echo "-- DONE --------------------"
	@echo "To see waveforms, open vlt_dump.vcd in a waveform viewer"
	@echo


clean:
	-rm -rf obj_dir logs *.log *.dmp *.vcd *.fst coverage.dat core




# ==========================
# this include the trace sys 
include ../Makefile
