#include "hash_table.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_LOAD_FACTOR_NUMERATOR 3
#define LOAD_FACTOR_DENOMINATOR 4

static char *duplicate_string(const char *source)
{
    size_t length;
    char *copy;

    length = strlen(source) + 1;
    copy = malloc(length);

    if (copy != NULL) {
        memcpy(copy, source, length);
    }

    return copy;
}

static void normalize_word(char *word)
{
    size_t i;

    for (i = 0; word[i] != '\0'; ++i) {
        word[i] = (char)tolower((unsigned char)word[i]);
    }
}

static size_t hash_word(const char *word, size_t bucket_count)
{
    unsigned long hash = 5381UL;
    const unsigned char *cursor = (const unsigned char *)word;

    while (*cursor != '\0') {
        hash = ((hash << 5) + hash) + (unsigned long)*cursor;
        ++cursor;
    }

    return (size_t)(hash % bucket_count);
}

/*
 * Caller must hold index->mutex.
 * Existing nodes and occurrence lists are preserved.
 */
static int resize_hash_table_locked(InvertedIndex *index,
                                    size_t new_bucket_count)
{
    size_t i;
    HashNode **new_buckets;

    if (new_bucket_count == 0) {
        return -1;
    }

    new_buckets = calloc(new_bucket_count, sizeof(*new_buckets));
    if (new_buckets == NULL) {
        return -1;
    }

    for (i = 0; i < index->bucket_count; ++i) {
        HashNode *node = index->buckets[i];

        while (node != NULL) {
            HashNode *next_node = node->next;
            size_t bucket = hash_word(node->word, new_bucket_count);

            node->next = new_buckets[bucket];
            new_buckets[bucket] = node;

            node = next_node;
        }
    }

    free(index->buckets);
    index->buckets = new_buckets;
    index->bucket_count = new_bucket_count;

    return 0;
}

int index_init(InvertedIndex *index, size_t bucket_count)
{
    if (index == NULL || bucket_count == 0) {
        return -1;
    }

    index->buckets = NULL;
    index->bucket_count = 0;
    index->word_count = 0;

    index->buckets = calloc(bucket_count, sizeof(*index->buckets));
    if (index->buckets == NULL) {
        return -1;
    }

    if (pthread_mutex_init(&index->mutex, NULL) != 0) {
        free(index->buckets);
        index->buckets = NULL;
        return -1;
    }

    index->bucket_count = bucket_count;
    index->word_count = 0;

    return 0;
}

void index_destroy(InvertedIndex *index)
{
    size_t i;

    if (index == NULL || index->buckets == NULL) {
        return;
    }

    for (i = 0; i < index->bucket_count; ++i) {
        HashNode *node = index->buckets[i];

        while (node != NULL) {
            HashNode *next_node = node->next;
            FilePosition *position = node->positions;

            while (position != NULL) {
                FilePosition *next_position = position->next;
                free(position->filename);
                free(position);
                position = next_position;
            }

            free(node->word);
            free(node);
            node = next_node;
        }
    }

    free(index->buckets);
    index->buckets = NULL;
    index->bucket_count = 0;
    index->word_count = 0;

    pthread_mutex_destroy(&index->mutex);
}

int index_add_occurrence(InvertedIndex *index, const char *word,
                         const char *filename, long position)
{
    char *normalized;
    size_t bucket;
    HashNode *node;
    FilePosition *occurrence;

    if (index == NULL || word == NULL || filename == NULL ||
        word[0] == '\0' || index->buckets == NULL) {
        return -1;
    }

    normalized = duplicate_string(word);
    if (normalized == NULL) {
        return -1;
    }

    normalize_word(normalized);

    occurrence = malloc(sizeof(*occurrence));
    if (occurrence == NULL) {
        free(normalized);
        return -1;
    }

    occurrence->filename = duplicate_string(filename);
    if (occurrence->filename == NULL) {
        free(occurrence);
        free(normalized);
        return -1;
    }

    occurrence->position = position;
    occurrence->next = NULL;

    pthread_mutex_lock(&index->mutex);

    bucket = hash_word(normalized, index->bucket_count);
    node = index->buckets[bucket];

    while (node != NULL && strcmp(node->word, normalized) != 0) {
        node = node->next;
    }

    if (node == NULL) {
        /*
         * Avoid overflow when checking the 0.75 load-factor threshold.
         * Resize only when adding a new unique word.
         */
        if (index->word_count >=
            (index->bucket_count / LOAD_FACTOR_DENOMINATOR) *
                INITIAL_LOAD_FACTOR_NUMERATOR +
            ((index->bucket_count % LOAD_FACTOR_DENOMINATOR) *
                INITIAL_LOAD_FACTOR_NUMERATOR) /
                LOAD_FACTOR_DENOMINATOR) {

            size_t maximum = (size_t)-1;

            if (index->bucket_count > (maximum - 1) / 2) {
                pthread_mutex_unlock(&index->mutex);
                free(occurrence->filename);
                free(occurrence);
                free(normalized);
                return -1;
            }

            if (resize_hash_table_locked(
                    index, index->bucket_count * 2 + 1) != 0) {
                pthread_mutex_unlock(&index->mutex);
                free(occurrence->filename);
                free(occurrence);
                free(normalized);
                return -1;
            }

            bucket = hash_word(normalized, index->bucket_count);
        }

        node = calloc(1, sizeof(*node));
        if (node == NULL) {
            pthread_mutex_unlock(&index->mutex);
            free(occurrence->filename);
            free(occurrence);
            free(normalized);
            return -1;
        }

        node->word = normalized;
        normalized = NULL;

        node->next = index->buckets[bucket];
        index->buckets[bucket] = node;
        ++index->word_count;
    }

    if (node->positions_tail == NULL) {
        node->positions = occurrence;
    } else {
        node->positions_tail->next = occurrence;
    }

    node->positions_tail = occurrence;

    pthread_mutex_unlock(&index->mutex);

    free(normalized);
    return 0;
}

HashNode *index_find_word(InvertedIndex *index, const char *word)
{
    char *normalized;
    size_t bucket;
    HashNode *node;

    if (index == NULL || word == NULL || index->buckets == NULL) {
        return NULL;
    }

    normalized = duplicate_string(word);
    if (normalized == NULL) {
        return NULL;
    }

    normalize_word(normalized);

    pthread_mutex_lock(&index->mutex);

    bucket = hash_word(normalized, index->bucket_count);
    node = index->buckets[bucket];

    while (node != NULL && strcmp(node->word, normalized) != 0) {
        node = node->next;
    }

    pthread_mutex_unlock(&index->mutex);

    free(normalized);
    return node;
}

void index_print_word(InvertedIndex *index, const char *word)
{
    HashNode *node;
    FilePosition *position;
    char *normalized;
    int found = 0;

    if (index == NULL || word == NULL) {
        fprintf(stderr, "Error: invalid search request.\n");
        return;
    }

    normalized = duplicate_string(word);
    if (normalized == NULL) {
        fprintf(stderr, "Error: memory allocation failed.\n");
        return;
    }

    normalize_word(normalized);

    pthread_mutex_lock(&index->mutex);

    if (index->buckets != NULL && index->bucket_count > 0) {
        size_t bucket = hash_word(normalized, index->bucket_count);

        node = index->buckets[bucket];

        while (node != NULL && strcmp(node->word, normalized) != 0) {
            node = node->next;
        }

        if (node != NULL) {
            for (position = node->positions;
                 position != NULL;
                 position = position->next) {
                printf("%s at position %ld\n",
                       position->filename, position->position);
                found = 1;
            }
        }
    }

    pthread_mutex_unlock(&index->mutex);

    free(normalized);

    if (!found) {
        printf("Word '%s' not found.\n", word);
    }
}

void index_print_stats(InvertedIndex *index)
{
    if (index == NULL) {
        return;
    }

    pthread_mutex_lock(&index->mutex);

    printf("Unique words indexed: %zu\n", index->word_count);
    printf("Hash table buckets: %zu\n", index->bucket_count);

    if (index->bucket_count > 0) {
        printf("Hash table load factor: %.3f\n",
               (double)index->word_count / (double)index->bucket_count);
    }

    pthread_mutex_unlock(&index->mutex);
}