#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "error_handling.h"

void display_error(const char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

int check_id3_tag_presence(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        display_error("Unable to open file.");
    }

    char tag[3];
    fseek(fp, -128, SEEK_END);
    fread(tag, 1, 3, fp);
    fclose(fp);

    return (strncmp(tag, "TAG", 3) == 0);
}