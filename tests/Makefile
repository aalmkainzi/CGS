CC     := cc
CFLAGS := -std=c23 -ggdb3 -I.. -D'cgs_assert(x, ...)=' -Wfatal-errors
SAN    := -fsanitize=address,undefined

BUILD  := build
OBJS   := $(patsubst %.c,$(BUILD)/%.o,$(wildcard *.c)) $(BUILD)/cgs.o
HDRS   := ../cgs.h test_common.h

.PHONY: all clean

all: test

test: $(OBJS)
	$(CC) $(SAN) $^ -o $@

$(BUILD)/%.o: %.c $(HDRS) | $(BUILD)
	$(CC) $(SAN) $(CFLAGS) -c $< -o $@

$(BUILD)/cgs.o: ../cgs.c ../cgs.h | $(BUILD)
	$(CC) $(SAN) $(CFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD) test
