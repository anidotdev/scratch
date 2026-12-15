CC = gcc
CFLAGS = -Wall -O2 -I../matmul
LDFLAGS = -lm

SRC = main.c ../matmul/mat.c
HDR = ../matmul/mat.h

main: $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o main $(LDFLAGS)

run: main
	./main

watch:
	ls $(SRC) $(HDR) Makefile | entr -c make run

.PHONY: run
