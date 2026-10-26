#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <pthread.h>
#include <stddef.h>

typedef struct FilePosition {
    char *filename;
    long position;
    struct FilePosition *next;
} FilePosition;

typedef struct HashNode {
    char *word;
    FilePosition *positions;
    FilePosition *positions_tail;
    struct HashNode *next;
} HashNode;

typedef struct InvertedIndex {
    HashNode **buckets;
    size_t bucket_count;
    size_t word_count;
    pthread_mutex_t mutex;
} InvertedIndex;

int index_init(InvertedIndex *index, size_t bucket_count);
void index_destroy(InvertedIndex *index);

int index_add_occurrence(InvertedIndex *index, const char *word,
                         const char *filename, long position);

HashNode *index_find_word(InvertedIndex *index, const char *word);

void index_print_word(InvertedIndex *index, const char *word);
void index_print_stats(InvertedIndex *index);

#endif