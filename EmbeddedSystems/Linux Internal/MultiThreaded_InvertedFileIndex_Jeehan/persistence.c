#include "persistence.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INDEX_MAGIC "MTIFIDX1"
#define MAX_SAVED_STRING (1024U * 1024U)

static int write_string(FILE *file, const char *string)
{
    uint32_t length = (uint32_t)strlen(string);
    if (fwrite(&length, sizeof(length), 1, file) != 1) {
        return -1;
    }
    return length == 0 || fwrite(string, 1, length, file) == length ? 0 : -1;
}

static char *read_string(FILE *file)
{
    uint32_t length;
    char *string;
    if (fread(&length, sizeof(length), 1, file) != 1 || length > MAX_SAVED_STRING) {
        return NULL;
    }
    string = malloc((size_t)length + 1);
    if (string == NULL) {
        return NULL;
    }
    if (length > 0 && fread(string, 1, length, file) != length) {
        free(string);
        return NULL;
    }
    string[length] = '\0';
    return string;
}

int save_index(InvertedIndex *index, const char *path)
{
    FILE *file;
    size_t i;
    uint64_t word_count = 0;
    int status = 0;

    if (index == NULL || path == NULL) {
        return -1;
    }
    file = fopen(path, "wb");
    if (file == NULL) {
        perror("Error opening index file for writing");
        return -1;
    }
    pthread_mutex_lock(&index->mutex);
    for (i = 0; i < index->bucket_count; ++i) {
        HashNode *node;
        for (node = index->buckets[i]; node != NULL; node = node->next) {
            ++word_count;
        }
    }
    if (fwrite(INDEX_MAGIC, 1, 8, file) != 8 ||
        fwrite(&word_count, sizeof(word_count), 1, file) != 1) {
        status = -1;
    }
    for (i = 0; status == 0 && i < index->bucket_count; ++i) {
        HashNode *node;
        for (node = index->buckets[i]; node != NULL && status == 0; node = node->next) {
            uint64_t count = 0;
            FilePosition *position;
            for (position = node->positions; position != NULL; position = position->next) {
                ++count;
            }
            if (write_string(file, node->word) != 0 ||
                fwrite(&count, sizeof(count), 1, file) != 1) {
                status = -1;
                break;
            }
            for (position = node->positions; position != NULL; position = position->next) {
                int64_t offset = (int64_t)position->position;
                if (write_string(file, position->filename) != 0 ||
                    fwrite(&offset, sizeof(offset), 1, file) != 1) {
                    status = -1;
                    break;
                }
            }
        }
    }
    pthread_mutex_unlock(&index->mutex);
    if (fclose(file) != 0) {
        status = -1;
    }
    if (status != 0) {
        fprintf(stderr, "Error: Failed to save index to '%s'.\n", path);
        remove(path);
        return -1;
    }
    printf("Index saved to %s\n", path);
    return 0;
}

int load_index(InvertedIndex *index, const char *path)
{
    FILE *file;
    char magic[8];
    uint64_t word_count;
    uint64_t i;
    int status = 0;

    if (index == NULL || path == NULL) {
        return -1;
    }
    file = fopen(path, "rb");
    if (file == NULL) {
        return -1;
    }
    if (fread(magic, 1, sizeof(magic), file) != sizeof(magic) ||
        memcmp(magic, INDEX_MAGIC, sizeof(magic)) != 0 ||
        fread(&word_count, sizeof(word_count), 1, file) != 1 || word_count > 10000000U) {
        fclose(file);
        fprintf(stderr, "Error: Invalid or corrupted index file '%s'.\n", path);
        return -1;
    }
    for (i = 0; i < word_count && status == 0; ++i) {
        char *word = read_string(file);
        uint64_t count;
        uint64_t j;
        if (word == NULL || fread(&count, sizeof(count), 1, file) != 1 || count > 100000000U) {
            free(word);
            status = -1;
            break;
        }
        for (j = 0; j < count; ++j) {
            char *filename = read_string(file);
            int64_t offset;
            if (filename == NULL || fread(&offset, sizeof(offset), 1, file) != 1 || offset < 0 ||
                index_add_occurrence(index, word, filename, (long)offset) != 0) {
                free(filename);
                status = -1;
                break;
            }
            free(filename);
        }
        free(word);
    }
    if (fclose(file) != 0) {
        status = -1;
    }
    if (status != 0) {
        fprintf(stderr, "Error: Could not completely load index file '%s'.\n", path);
        return -1;
    }
    printf("Index loaded from %s\n", path);
    return 0;
}

int delete_index_file(const char *path)
{
    if (remove(path) != 0) {
        perror("Error deleting index file");
        return -1;
    }
    printf("Index file '%s' deleted successfully.\n", path);
    return 0;
}
