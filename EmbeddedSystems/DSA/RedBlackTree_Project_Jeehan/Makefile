CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
TARGET = rbt
SOURCES = main.c insert.c delete.c search.c min_max.c display.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.c rbt.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
