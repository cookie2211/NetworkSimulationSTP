TARGET_EXEC ?= STP_Godmode

BUILD_DIR ?= build
TARGET_DIR ?= bin
SRC_DIRS ?= .

SRCS := $(shell find $(SRC_DIRS) -name "*.c")
OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

INC_DIRS := $(shell find $(SRC_DIRS) -type d)
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

CFLAGS ?= -O3 -Wall -Wextra -Wno-unused-parameter -MMD -MP $(INC_FLAGS)
LDFLAGS += -lm

.PHONY: all clean

all: $(TARGET_DIR)/$(TARGET_EXEC)

$(TARGET_DIR)/$(TARGET_EXEC): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $^ -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	$(RM) -r $(BUILD_DIR) $(TARGET_DIR)
