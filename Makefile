CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

OBJ = main.o archiver.o xor_cipher.o

all: archiver

archiver: $(OBJ)
	$(CC) $(CFLAGS) -o archiver $(OBJ)

main.o: main.c archiver.h
archiver.o: archiver.c archiver.h xor_cipher.h
xor_cipher.o: xor_cipher.c xor_cipher.h

clean:
	rm -f $(OBJ) archiver

.PHONY: all clean