CC      := gcc
CFLAGS  := -g -Wall -Wextra -O2 -I.

# your “library” modules + driver
SRC := solver.c linear.c nonlinear.c add_component.c newton.c \
       input_funcs.c driver.c

TEST_SRCS := $(wildcard tests/test_*.c)
TESTS     := $(patsubst tests/%.c,%,$(TEST_SRCS))

.PHONY: all clean

all: $(TESTS)

# each test links *all* the SRC plus its own test_*.c
$(TESTS): %: tests/%.c $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC) $<

clean:
	rm -f $(TESTS) *.o
