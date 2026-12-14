CC = gcc
CFLAGS = -Wall -Wextra -O2
SRC = main.c mat.c
HDR = mat.h

main: $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o main

run: main
	./main

watch:
	ls $(SRC) $(HDR) Makefile | entr -c make run

clean:
	rm -f main

.PHONY: run watch clean
