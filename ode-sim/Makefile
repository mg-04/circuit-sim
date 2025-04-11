CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = companion-sim
SRC = companion-sim.c
HEADERS = circuit.h

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)