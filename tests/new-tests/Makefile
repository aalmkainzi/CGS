CC      := cc
CFLAGS  := -ggdb -std=c23 -I../.. -D'cgs_assert(x, ...)='
SAN     := -fsanitize=address,undefined

TARGET  := test
BUILD   := build

SRCS := $(wildcard *.c) ../../cgs.c
OBJS := $(patsubst %.c,$(BUILD)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(SANS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD) $(TARGET)

-include $(DEPS)