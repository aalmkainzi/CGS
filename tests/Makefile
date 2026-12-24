CC     := cc
CFLAGS := -std=c23 -ggdb3 -I.. -Wfatal-errors
SAN    := -fsanitize=address,undefined

# cgs_assert is defined only for cgs.c: it reports to cgs_test_assert_ in main.c, which logs
# it and doesn't stop the program. \# is a literal # (stringification), not a comment.
CGS_ASSERT := -D'cgs_assert(x, ...)=do { void cgs_test_assert_(bool, const char *, const char *, const char *, int); cgs_test_assert_(!!(x), \#x, "" \#__VA_ARGS__, __FILE__, __LINE__); } while (0)'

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
	$(CC) $(SAN) $(CFLAGS) $(CGS_ASSERT) -c $< -o $@

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD) test
