#include "index.h"

#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 4096

typedef struct WorkQueue {
    InvertedIndex *index;
    char **filenames;
    size_t file_count;
    size_t next_file;
    pthread_mutex_t mutex;
    int failed;
} WorkQueue;

static int index_file(InvertedIndex *index, const char *filename)
{
    FILE *file = fopen(filename, "rb");
    char word[MAX_WORD_LENGTH + 1];
    size_t length = 0;
    int ch;
    long word_start = 0;
    int status = 0;

    if (file == NULL) {
        fprintf(stderr, "Warning: Could not open file '%s'.\n", filename);
        return -1;
    }
    while (1) {
        long offset = ftell(file);
        ch = fgetc(file);
        if (ch == EOF || !isalnum((unsigned char)ch)) {
            if (length > 0) {
                word[length] = '\0';
                if (index_add_occurrence(index, word, filename, word_start) != 0) {
                    fprintf(stderr, "Error: Could not index word from '%s'.\n", filename);
                    status = -1;
                    break;
                }
                length = 0;
            }
            if (ch == EOF) {
                break;
            }
        } else {
            if (length == 0) {
                word_start = offset;
            }
            if (length < MAX_WORD_LENGTH) {
                word[length++] = (char)ch;
            } else {
                fprintf(stderr, "Warning: Word longer than %d characters skipped in '%s'.\n",
                        MAX_WORD_LENGTH, filename);
                length = 0;
                while ((ch = fgetc(file)) != EOF && isalnum((unsigned char)ch)) {
                }
            }
        }
    }
    if (ferror(file)) {
        fprintf(stderr, "Warning: Error while reading '%s'.\n", filename);
        status = -1;
    }
    fclose(file);
    return status;
}

static void *worker(void *argument)
{
    WorkQueue *queue = argument;
    while (1) {
        size_t file_index;
        pthread_mutex_lock(&queue->mutex);
        if (queue->next_file >= queue->file_count) {
            pthread_mutex_unlock(&queue->mutex);
            break;
        }
        file_index = queue->next_file++;
        pthread_mutex_unlock(&queue->mutex);

        printf("Thread %lu indexing %s\n", (unsigned long)pthread_self(),
               queue->filenames[file_index]);
        if (index_file(queue->index, queue->filenames[file_index]) != 0) {
            pthread_mutex_lock(&queue->mutex);
            queue->failed = 1;
            pthread_mutex_unlock(&queue->mutex);
        }
    }
    return NULL;
}

int build_index(InvertedIndex *index, char **filenames, size_t file_count,
                size_t thread_count)
{
    pthread_t *threads;
    WorkQueue queue;
    size_t created = 0;
    size_t i;
    struct timespec start;
    struct timespec end;
    double elapsed;

    if (index == NULL || filenames == NULL || file_count == 0 || thread_count == 0) {
        fprintf(stderr, "Error: At least one file and one thread are required.\n");
        return -1;
    }
    if (thread_count > file_count) {
        thread_count = file_count;
    }
    threads = calloc(thread_count, sizeof(*threads));
    if (threads == NULL) {
        fprintf(stderr, "Error: Could not allocate worker threads.\n");
        return -1;
    }
    queue.index = index;
    queue.filenames = filenames;
    queue.file_count = file_count;
    queue.next_file = 0;
    queue.failed = 0;
    if (pthread_mutex_init(&queue.mutex, NULL) != 0) {
        free(threads);
        fprintf(stderr, "Error: Could not initialize work queue.\n");
        return -1;
    }

    clock_gettime(CLOCK_MONOTONIC, &start);
    printf("Indexing %zu file%s using %zu thread%s...\n", file_count,
           file_count == 1 ? "" : "s", thread_count, thread_count == 1 ? "" : "s");
    for (i = 0; i < thread_count; ++i) {
        if (pthread_create(&threads[i], NULL, worker, &queue) != 0) {
            fprintf(stderr, "Error: Could not create worker thread.\n");
            pthread_mutex_lock(&queue.mutex);
            queue.failed = 1;
            pthread_mutex_unlock(&queue.mutex);
            break;
        }
        ++created;
    }
    for (i = 0; i < created; ++i) {
        pthread_join(threads[i], NULL);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed = (double)(end.tv_sec - start.tv_sec) +
              (double)(end.tv_nsec - start.tv_nsec) / 1000000000.0;
    printf("Indexing complete.\nElapsed time: %.6f seconds (threads=%zu, files=%zu)\n",
           elapsed, thread_count, file_count);
    pthread_mutex_destroy(&queue.mutex);
    free(threads);
    return queue.failed ? -1 : 0;
}
