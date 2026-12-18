CC = gcc
CFLAGS = -O -Wall -W -pedantic -ansi -std=c99

prototype: prototype.o read_file.o
	$(CC) $(CFLAGS) -lcurses -o prototype prototype.o read_file.o

prototype.o: prototype.c read_file.h
	$(CC) $(CFLAGS) -c prototype.c

read_file.o: read_file.c read_file.h
	$(CC) $(CFLAGS) -c read_file.c

run: prototype
	./prototype

clean:
	rm -f *.o prototype
