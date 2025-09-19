# TONCEA Andreea Catalina 314CA
CC=gcc
CFLAGS=-Wall -Wextra -std=c99


build: main.c
	$(CC) $(CFLAGS) -g -o tema1 main.c -lm

run: build
	./tema1

clean:
	rm -f tema1

