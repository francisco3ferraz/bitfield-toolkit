CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic

test: test_bitfield
	./test_bitfield

test_bitfield: test_bitfield.c bitfield.h
	$(CC) $(CFLAGS) -o $@ test_bitfield.c

clean:
	rm -f test_bitfield

.PHONY: test clean
