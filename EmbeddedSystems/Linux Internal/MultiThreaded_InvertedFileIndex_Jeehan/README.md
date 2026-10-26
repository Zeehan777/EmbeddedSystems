# Multi-Threaded Inverted File Index

A C-based text-search system that uses a hash-table-based inverted index and POSIX threads. Each indexed word maps to its occurrences, including the source filename and zero-based byte offset.

## Requirements

- GCC with C11 support
- POSIX threads (`pthread`)
- Linux or Windows Subsystem for Linux (WSL)

## Build

Compile the project using:

```bash
make
```

To remove generated object files, the executable, and the saved index:

```bash
make clean
```

## Commands

### 1. Index Files

Index multiple files using the default worker count:

```bash
./search index sample1.txt sample2.txt
```

### 2. Index Files with a Specified Thread Count

Specify the number of worker threads using the `-t` option:

```bash
./search index -t 4 sample1.txt sample2.txt
```

The default worker count is 8. The number of workers is reduced automatically when fewer files are supplied. The supported thread-count range is 1 to 256.

### 3. Search for a Word

Search for a word in the indexed files:

```bash
./search search success
```

Search is case-insensitive, so uppercase and lowercase queries return the same results:

```bash
./search search SUCCESS
```

The output includes the source filename and the zero-based byte offset of each occurrence.

### 4. Delete the Saved Index

Delete the persistent index:

```bash
./search delete
```

An index must be created again before performing another search.

## Features

- **Inverted Index:** Maps each indexed word to its occurrences in source files.
- **Hash Table:** Uses linked-list collision resolution to handle hash collisions.
- **Dynamic Hash Table Resizing:** Increases the number of buckets as the number of unique words grows, helping control the load factor.
- **Thread-Safe Indexing:** Uses POSIX threads and mutex synchronization to coordinate concurrent index updates.
- **Configurable Thread Count:** Supports a default of 8 workers and a user-specified thread count.
- **Persistent Storage:** Saves the index to `index.dat` and loads it for subsequent searches.
- **Case-Insensitive Search:** Allows searches regardless of the capitalization of the query.
- **Occurrence Tracking:** Records filenames and zero-based byte offsets for indexed words.
- **Performance Reporting:** Reports indexing elapsed time, worker count, file count, unique word count, bucket count, and hash table load factor.
- **Input Validation:** Rejects invalid thread counts and handles searches when no valid index exists.

## Project Structure

- `main.c`: Command-line interface and command handling.
- `hash_table.c`: Hashing, collision resolution, occurrence management, synchronization, and resizing.
- `hash_table.h`: Hash table data structures and function declarations.
- `index.c`: File tokenization, indexing, and worker-thread scheduling.
- `index.h`: Indexing function declarations.
- `search.c`: Search command implementation.
- `search.h`: Search function declarations.
- `persistence.c`: Saving, loading, and deleting the persistent index.
- `persistence.h`: Persistence function declarations.
- `sample1.txt`: Sample input text file.
- `sample2.txt`: Sample input text file.
- `Makefile`: Build instructions.
- `README.md`: Project documentation.
- `index.dat`: Generated persistent index file created during indexing.

## Indexing and Search Behavior

- Words consist of alphanumeric bytes; punctuation and whitespace separate words.
- Search is case-insensitive.
- Character positions are zero-based byte offsets in the input file.
- The index is stored in the binary file `index.dat`.
- Running the indexing command rebuilds the index for the supplied input files.
- Source files should be re-indexed whenever their contents change.

## Sample Output

Example indexing command:

```text
./search index -t 2 sample1.txt sample2.txt
```

Example output:

```text
Indexing 2 files using 2 threads...
Indexing complete.
Index saved to index.dat
Unique words indexed: 61
Hash table buckets: 10007
Hash table load factor: 0.006
Index saved successfully to 'index.dat'.
```

Example search command:

```text
./search search success
```

Example output:

```text
Index loaded from index.dat
sample1.txt at position 79
sample2.txt at position 44
```

The exact elapsed time and the order of search results may vary between runs.

## Limitations

- This is a learning project and is not intended to be a production search engine.
- The binary index format uses native integer byte order and is intended for use with a compatible build on the same platform.
- The index should be regenerated if the source documents change.
- The index file must exist and be valid before searching.
- Indexing performance depends on file size, the number of files, thread count, and available system resources.

## Conclusion

This project demonstrates inverted indexing, hash table collision resolution and resizing, multithreaded file processing, mutex synchronization, persistent storage, and case-insensitive text searching using C and POSIX threads.