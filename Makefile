CC=gcc
CFLAGS=-Wall -Wextra -g

all: index search

index: main.c index.c index.h
	$(CC) $(CFLAGS) main.c index.c -o index

search: main_search.c search.c search.h index.h
	$(CC) $(CFLAGS) main_search.c search.c -o search

clean:
	rm -f index search
