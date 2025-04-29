# Makefile for main and solver

# Compiler and flags
CC = gcc
CFLAGS = -O2 -Wall -Wextra -I$(INC_DIR)

# Include directory for circuit.h
INC_DIR = ../ode-sim

# Targets
main: main.o pivot.o pivot_swapper.o inner.o backsub.o fp.o
	$(CC) $(CFLAGS) -o $@ $^

main.o: main.c pivot.c pivot.h pivot_swapper.c pivot_swapper.h inner.c inner.h backsub.c backsub.h fp.c fp.h gaussian.h
	$(CC) $(CFLAGS) -c $< -o $@

pivot.o: pivot.c pivot.h gaussian.h
	$(CC) $(CFLAGS) -c $< -o $@

pivot_swapper.o: pivot_swapper.c pivot_swapper.h gaussian.h
	$(CC) $(CFLAGS) -c $< -o $@

inner.o: inner.c inner.h gaussian.h
	$(CC) $(CFLAGS) -c $< -o $@

backsub.o: backsub.c backsub.h gaussian.h fp.h
	$(CC) $(CFLAGS) -c $< -o $@

fp.o: fp.c fp.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f main main.o solver.o