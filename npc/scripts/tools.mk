LIBCAPSTONE        = $(WORK_DIR)/tools/capstone/repo/libcapstone.so.5
SIM_CSRCS_INCLUDE += -I $(WORK_DIR)/tools/capstone/repo/include
SIM_CSRCS_LIBS    += -ldl
csrc/host/disasm.c: $(LIBCAPSTONE)
$(LIBCAPSTONE):
	$(MAKE) -C $(WORK_DIR)/tools/capstone
