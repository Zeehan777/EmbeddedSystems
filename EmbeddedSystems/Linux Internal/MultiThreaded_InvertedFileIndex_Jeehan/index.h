#ifndef INDEX_H
#define INDEX_H

#include "hash_table.h"
#include <stddef.h>

int build_index(InvertedIndex *index, char **filenames, size_t file_count,
                size_t thread_count);

#endif
