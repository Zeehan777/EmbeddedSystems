CC=gcc
CFLAGS=-Wall -Wextra -Werror -std=c11 -D_POSIX_C_SOURCE=200809L
COMMON=tftp.o udp.o file.o
all: server client
server: server.o $(COMMON)
	$(CC) $(CFLAGS) -o $@ $^
client: client.o $(COMMON)
	$(CC) $(CFLAGS) -o $@ $^
%.o: %.c
	$(CC) $(CFLAGS) -c $<
clean:
	rm -f *.o server client
