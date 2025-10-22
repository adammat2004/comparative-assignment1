CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -O2

all: fsa

fsa: main.o fsa.o set.o
	$(CC) $(CFLAGS) -o fsa main.o fsa.o set.o

main.o: main.c fsa.h set.h
fsa.o: fsa.c fsa.h set.h
set.o: set.c set.h

clean:
	rm -f *.o fsa