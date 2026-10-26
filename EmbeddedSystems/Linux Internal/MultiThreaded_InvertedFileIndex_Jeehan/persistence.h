#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include "hash_table.h"

int save_index(InvertedIndex *index, const char *path);
int load_index(InvertedIndex *index, const char *path);
int delete_index_file(const char *path);

#endif
