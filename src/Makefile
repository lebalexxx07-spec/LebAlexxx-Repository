CC = gcc
CFLAGS = -Wall -Wextra -std=c99

all: test

mymalloc.o: mymalloc.c mymalloc.h
	$(CC) $(CFLAGS) -c mymalloc.c

test: mymalloc.o test.c
	$(CC) $(CFLAGS) -o test test.c mymalloc.o

run: test
	./test

clean:
	rm -f *.o test