#include "hash_table.h"
#include "index.h"
#include "persistence.h"
#include "search.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_BUCKET_COUNT 10007U
#define DEFAULT_THREAD_COUNT 8U
#define INDEX_FILE "index.dat"

static void print_usage(const char *program)
{
    printf("Usage:\n");
    printf("  %s index [-t thread_count] <file1> <file2> ...\n", program);
    printf("  %s search <word>\n", program);
    printf("  %s delete\n", program);
}

static int parse_thread_count(const char *text, size_t *value)
{
    char *end = NULL;
    unsigned long parsed;

    errno = 0;
    parsed = strtoul(text, &end, 10);

    if (errno != 0 ||
        end == text ||
        *end != '\0' ||
        text[0] == '-' ||
        parsed == 0 ||
        parsed > 256UL ||
        parsed > (unsigned long)SIZE_MAX) {
        return -1;
    }

    *value = (size_t)parsed;
    return 0;
}

int main(int argc, char **argv)
{
    InvertedIndex index;
    int result = EXIT_FAILURE;

    if (argc < 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "delete") == 0) {
        if (argc != 2) {
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }

        if (delete_index_file(INDEX_FILE) != 0) {
            fprintf(stderr, "Error: Could not delete index file '%s'.\n",
                    INDEX_FILE);
            return EXIT_FAILURE;
        }

        printf("Index deleted successfully.\n");
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "search") == 0) {
        if (argc != 3) {
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }

        if (index_init(&index, DEFAULT_BUCKET_COUNT) != 0) {
            fprintf(stderr, "Error: Could not initialize index.\n");
            return EXIT_FAILURE;
        }

        if (load_index(&index, INDEX_FILE) != 0) {
            fprintf(stderr,
                    "Error: No valid index exists. Please index files first.\n");
        } else {
            search_word(&index, argv[2]);
            result = EXIT_SUCCESS;
        }

        index_destroy(&index);
        return result;
    }

    if (strcmp(argv[1], "index") == 0) {
        size_t thread_count = DEFAULT_THREAD_COUNT;
        int first_file = 2;
        size_t file_count;
        int build_result;

        if (first_file < argc &&
            strcmp(argv[first_file], "-t") == 0) {
            if (first_file + 1 >= argc ||
                parse_thread_count(argv[first_file + 1],
                                   &thread_count) != 0) {
                fprintf(stderr,
                        "Error: Thread count must be an integer from 1 to 256.\n");
                print_usage(argv[0]);
                return EXIT_FAILURE;
            }

            first_file += 2;
        }

        if (first_file >= argc) {
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }

        file_count = (size_t)(argc - first_file);

        if (index_init(&index, DEFAULT_BUCKET_COUNT) != 0) {
            fprintf(stderr, "Error: Could not initialize index.\n");
            return EXIT_FAILURE;
        }

        build_result = build_index(
            &index,
            &argv[first_file],
            file_count,
            thread_count
        );

        if (build_result != 0) {
            fprintf(stderr,
                    "Error: Indexing failed. The index was not saved.\n");
        } else if (save_index(&index, INDEX_FILE) != 0) {
            fprintf(stderr,
                    "Error: Could not save index to '%s'.\n",
                    INDEX_FILE);
        } else {
            index_print_stats(&index);
            printf("Index saved successfully to '%s'.\n", INDEX_FILE);
            result = EXIT_SUCCESS;
        }

        index_destroy(&index);
        return result;
    }

    print_usage(argv[0]);
    return EXIT_FAILURE;
}