# Makefile - builds every program for Worksheet 1 (run `make` from the repo root)

NASM   = nasm
CC     = gcc
NFLAGS = -f elf -I src/
CFLAGS = -m32

PROGS = src/task1 src/task1_2 src/task2_1 src/task2_2 src/task2_3

.PHONY: all clean

# default target: build every program
all: $(PROGS)

# link: each program = its own object + the C driver + the I/O library
$(PROGS): src/%: src/%.o src/driver.o src/asm_io.o
	$(CC) $(CFLAGS) $^ -o $@

# assemble any .asm file (they %include asm_io.inc)
src/%.o: src/%.asm src/asm_io.inc
	$(NASM) $(NFLAGS) $< -o $@

# compile the C driver
src/driver.o: src/driver.c
	$(CC) $(CFLAGS) -c $< -o $@

# delete everything make built
clean:
	rm -f src/*.o $(PROGS)