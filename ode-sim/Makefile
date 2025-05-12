CC      := gcc
CFLAGS  := -g -Wall -Wextra -O2 -I.

# ─── your core library modules (no mains in here) ─────────────
MODULE_SRCS := solver.c \
               linear.c \
               nonlinear.c \
               add_component.c \
               newton.c \
               input_funcs.c
MODULE_OBJS := $(MODULE_SRCS:.c=.o)

# ─── the driver, which defines main(), the globals, and calls setup()/print_row()
DRIVER_SRC := driver.c
DRIVER_HDR := driver.h circuit.h
DRIVER_OBJ := driver.o

# ─── discover every test under tests/test_*.c ────────────────
TEST_SRCS := $(wildcard tests/test_*.c)
TEST_OBJS := $(TEST_SRCS:%.c=%.o)
TESTS     := $(patsubst tests/%.c,%,$(TEST_SRCS))

.PHONY: all clean
all: $(TESTS)

# ─── build modules ────────────────────────────────────────────
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# ─── build driver.o (only depends on its own source + headers) ─
driver.o: $(DRIVER_SRC) $(DRIVER_HDR)
	$(CC) $(CFLAGS) -c $(DRIVER_SRC) -o driver.o

# ─── compile each test into its own object ───────────────────
tests/%.o: tests/%.c driver.h circuit.h
	$(CC) $(CFLAGS) -c $< -o $@

# ─── link each test ──────────────────────────────────────────
# each test pulls in:
#   1) the test object    tests/foo.o    (defines setup(), print_row(), time_step, nsteps…)
#   2) all module objects solver.o …      (the “engine”)
#   3) driver.o                         (the main() + globals)
$(TESTS): %: tests/%.o $(MODULE_OBJS) driver.o
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(MODULE_OBJS) driver.o tests/*.o $(TESTS)
