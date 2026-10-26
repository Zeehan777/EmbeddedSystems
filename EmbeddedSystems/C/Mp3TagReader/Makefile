CC = gcc
CFLAGS = -Wall -Wextra -std=c11
OBJ = main.o error_handling.o id3_reader.o id3_writer.o id3_utils.o

mp3tagreader: $(OBJ)
	$(CC) $(CFLAGS) -o mp3tagreader $(OBJ)

main.o: main.c main.h id3_reader.h id3_writer.h error_handling.h
error_handling.o: error_handling.c error_handling.h
id3_reader.o: id3_reader.c id3_reader.h id3_utils.h error_handling.h
id3_writer.o: id3_writer.c id3_writer.h id3_reader.h id3_utils.h
id3_utils.o: id3_utils.c id3_utils.h

clean:
	rm -f *.o mp3tagreader