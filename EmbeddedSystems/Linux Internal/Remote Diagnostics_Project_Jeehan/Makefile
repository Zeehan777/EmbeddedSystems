CC := gcc
CFLAGS := -Wall -Wextra -Werror -std=c11 -D_POSIX_C_SOURCE=200809L
LDFLAGS := -pthread

COMMON_OBJ := common.o
SERVER_OBJ := server.o process_info.o $(COMMON_OBJ)
CLIENT_OBJ := client.o $(COMMON_OBJ)

.PHONY: all clean
all: server client

server: $(SERVER_OBJ)
	$(CC) $(CFLAGS) -o $@ $(SERVER_OBJ) $(LDFLAGS)

client: $(CLIENT_OBJ)
	$(CC) $(CFLAGS) -o $@ $(CLIENT_OBJ) $(LDFLAGS)

server.o: server.c common.h process_info.h
client.o: client.c common.h
process_info.o: process_info.c process_info.h
common.o: common.c common.h

clean:
	rm -f server client *.o
