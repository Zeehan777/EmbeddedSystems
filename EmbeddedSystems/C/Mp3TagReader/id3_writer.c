#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "id3_writer.h"
#include "id3_reader.h"
#include "id3_utils.h"

int write_id3_tags(const char *filename, const TagData *data) {
    FILE *fp = fopen(filename, "r+b");
    if (!fp) {
        return 1;
    }

    char buffer[128];
    memset(buffer, 0, sizeof(buffer));
    memcpy(buffer, "TAG", 3);

    if (data->title)   strncpy(buffer + 3, data->title, 30);
    if (data->artist)  strncpy(buffer + 33, data->artist, 30);
    if (data->album)   strncpy(buffer + 63, data->album, 30);
    if (data->year)    strncpy(buffer + 93, data->year, 4);
    if (data->comment) strncpy(buffer + 97, data->comment, 30);
    if (data->genre)   buffer[127] = (unsigned char)atoi(data->genre);

    fseek(fp, -128, SEEK_END);
    fwrite(buffer, 1, 128, fp);
    fclose(fp);

    return 0;
}

int edit_tag(const char *filename, const char *tag, const char *value) {
    TagData *data = read_id3_tags(filename);
    if (!data) {
        return 1;
    }

    if (strcmp(tag, "title") == 0) {
        free(data->title); data->title = strdup(value);
    } else if (strcmp(tag, "artist") == 0) {
        free(data->artist); data->artist = strdup(value);
    } else if (strcmp(tag, "album") == 0) {
        free(data->album); data->album = strdup(value);
    } else if (strcmp(tag, "year") == 0) {
        free(data->year); data->year = strdup(value);
    } else if (strcmp(tag, "comment") == 0) {
        free(data->comment); data->comment = strdup(value);
    } else if (strcmp(tag, "genre") == 0) {
        free(data->genre); data->genre = strdup(value);
    } else {
        free_tag_data(data);
        return 2;
    }

    int result = write_id3_tags(filename, data);
    free_tag_data(data);
    return result;
}