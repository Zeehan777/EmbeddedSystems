CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

TARGET = inverted_index

SRC = main.c common.c create_database.c LL_operations.c display_database.c search_database.c update_database.c save_database.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)