.PHONY: build run clean
CC = gcc
CFLAGS = -g -Wall -O0 -std=c23

sources = $(wildcard $(dir)/*.c) # Note for me: wildcard searches *.c files
objects = $(sources:.c=.o) # Sustitution, not search
dir = day_$(day) # Argument given in cli


build: $(objects)
	ifndef day
	$(error No day selected: Use make day=N)
	endif
	$(CC) $^ -o ./$(dir)/main

$(objects): %.o: %.c
	$(CC) -c $^ -o $@

run:
	./$(dir)/main

clean:
	rm $(wildcard day_*/*.o) $(wildcard day_*/*.exe)
