# if is shared lib
ifeq ($(SHARE),1)
SO = -so
CFLAGS  += -fPIC -fvisibility=hidden
LDFLAGS += -shared -fPIC
endif

WORK_DIR  = $(shell pwd)
BUILD_DIR = $(WORK_DIR)/build

# append to the previous one
INC_PATH := $(WORK_DIR)/include $(INC_PATH)
OBJ_DIR   = $(BUILD_DIR)/obj-$(NAME)$(SO)
OBJS      = $(SRCS:%.c=$(OBJ_DIR)/%.o)
LIBS     := $(LIBS)
BINARY    = $(BUILD_DIR)/$(NAME)$(SO)

include $(NEMU_HOME)/tools/feature.mk

# Compilation flags
ifeq ($(CC),clang)
CXX := clang++
else
CXX := g++
endif
LD := $(CXX)
INCLUDES = $(addprefix -I, $(INC_PATH))
CFLAGS  := -O2 -MMD -Wall -Werror $(INCLUDES) $(CFLAGS)
CFLAGS  := $(CFLAGS) -Wno-unused-variable
LDFLAGS := -O2 $(LDFLAGS)

$(OBJ_DIR)/%.o: %.c
	@echo + CC $<
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c -o $@ $<
	$(call call_fixdep, $(@:.o=.d), $@)

# Depencies
-include $(OBJS:.o=.d)


$(BINARY):: $(OBJS)
	@echo + LD $@
	@$(LD) -o $@ $(OBJS) $(LDFLAGS) $(LIBS)

app: $(BINARY)

clean:
	-rm -rf $(BUILD_DIR)
.PHONY: app clean
