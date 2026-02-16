# Makefile for N-Body Gravity Simulation

CC = gcc
CFLAGS = -Wall -Wextra -O3 -std=c11
LDFLAGS = -lSDL2 -lm

# Detect OS
ifeq ($(OS),Windows_NT)
    EXECUTABLE = nbody.exe
    LDFLAGS = -lmingw32 -lSDL2main -lSDL2 -lm
else
    EXECUTABLE = nbody
endif

SOURCES = main.c physics.c render.c input.c util.c
OBJECTS = $(SOURCES:.c=.o)
HEADERS = body.h physics.h render.h input.h util.h

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(EXECUTABLE) $(LDFLAGS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXECUTABLE)

run: $(EXECUTABLE)
	./$(EXECUTABLE)

.PHONY: all clean run
