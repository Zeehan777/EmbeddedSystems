CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

TARGET = apc

SRC = main.c addition.c subtraction.c multiplication.c division.c

OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c apc.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

re: clean all