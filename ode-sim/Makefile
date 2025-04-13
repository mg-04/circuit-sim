CC = gcc
CFLAGS = -g -Wall -Wextra -O2

# your sources
SRCS    = solver.c linear.c nonlinear.c register.c newton.c main.c
OBJS    = $(SRCS:.c=.o)

# final executable
TARGET  = simulator

# default target
all: $(TARGET)

# link
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# compile (also recompile if circuit.h changes)
%.o: %.c circuit.h
	$(CC) $(CFLAGS) -c $<

# clean up
.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJS)