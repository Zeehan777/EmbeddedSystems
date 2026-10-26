#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "id3_reader.h"
#include "error_handling.h"

TagData* read_id3_tags(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        display_error("Unable to open file.");
        return NULL;
    }

    fseek(fp, -128, SEEK_END);
    char buffer[128];
    if (fread(buffer, 1, 128, fp) != 128) {
        fclose(fp);
        display_error("Failed to read file data.");
        return NULL;
    }
    fclose(fp);

    if (strncmp(buffer, "TAG", 3) != 0) {
        return NULL;
    }

    TagData *data = create_tag_data();
    data->version = strdup("ID3v1");
    data->title   = strndup(buffer + 3, 30);
    data->artist  = strndup(buffer + 33, 30);
    data->album   = strndup(buffer + 63, 30);
    data->year    = strndup(buffer + 93, 4);
    data->comment = strndup(buffer + 97, 30);

    char genre_str[4];
    snprintf(genre_str, sizeof(genre_str), "%d", (unsigned char)buffer[127]);
    data->genre = strdup(genre_str);

    return data;
}

void display_metadata(const TagData *data) {
    if (!data) {
        display_error("No metadata to display.");
        return;
    }

    printf("Version : %s\n", data->version);
    printf("Title   : %s\n", data->title);
    printf("Artist  : %s\n", data->artist);
    printf("Album   : %s\n", data->album);
    printf("Year    : %s\n", data->year);
    printf("Comment : %s\n", data->comment);
    printf("Genre   : %s\n", data->genre);
}

void view_tags(const char *filename) {
    TagData *data = read_id3_tags(filename);
    if (!data) {
        display_error("Failed to read ID3 tags.");
        return;
    }
    display_metadata(data);
    free_tag_data(data);
}