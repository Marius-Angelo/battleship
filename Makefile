CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: battleship

battleship: main.o battleship.o
	$(CC) $(CFLAGS) -o battleship main.o battleship.o

main.o: main.c battleship.h
	$(CC) $(CFLAGS) -c main.c

battleship.o: battleship.c battleship.h
	$(CC) $(CFLAGS) -c battleship.c

clean:
	rm -f *.o battleship
