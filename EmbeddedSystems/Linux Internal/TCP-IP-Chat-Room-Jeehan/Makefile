CC = gcc
CFLAGS = -Wall -Wextra -pthread

all: server client

server: server.c server_fun.c server.h
	$(CC) $(CFLAGS) server.c server_fun.c -o server

client: client.c client.h
	$(CC) $(CFLAGS) client.c -o client

clean:
	rm -f server client
