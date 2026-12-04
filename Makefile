CC := gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic

all: lab3.exe benchmark.exe

lab3.exe: main.c file_io.c input.c stack.c sorts.c file_io.h input.h stack.h sorts.h Makefile
	$(CC) $(CFLAGS) main.c file_io.c input.c stack.c sorts.c -o lab3.exe

benchmark.exe: benchmark.c input.c stack.c sorts.c input.h stack.h sorts.h Makefile
	$(CC) $(CFLAGS) benchmark.c input.c stack.c sorts.c -o benchmark.exe

clean:
	rm -f lab3.exe benchmark.exe