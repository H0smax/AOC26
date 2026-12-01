.PHONY: build run clean
CC = gcc
CFLAGS = -g -Wall -O0 -std=c23

# Note for me: wildcard searches *.c files
sources = $(wildcard $(dir)/*.c)
# Sustitution, not search
objects = $(sources:.c=.o)

# Argument given in cli
dir = days/day_$(day)


build: $(objects)
	$(if $(day),,$(error No day selected: Use make day=N))
	$(CC) $^ -o ./$(dir)/main

$(objects): %.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run:
	cd $(dir) && main

clean:
	rm $(wildcard day_*/*.o) $(wildcard day_*/*.exe)
