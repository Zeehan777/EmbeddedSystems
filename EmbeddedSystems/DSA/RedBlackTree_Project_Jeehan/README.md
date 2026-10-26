# Red-Black Tree — Emertxe Data Structures Project

## Overview

This project implements a Red-Black Tree in C, a self-balancing binary search tree that maintains efficient search, insertion, and deletion operations.

## Features

* Insert nodes while maintaining Red-Black Tree properties
* Delete a specified node
* Search for a value
* Find and delete the minimum value
* Find and delete the maximum value
* Display the tree nodes with their colors
* Reject duplicate values
* Handle empty-tree operations

## Project Files

* `main.c` — Menu-driven interface
* `rbt.h` — Data structures, constants, and function declarations
* `insert.c` — Node insertion and balancing
* `delete.c` — Node deletion and balancing
* `search.c` — Search operation
* `min_max.c` — Minimum and maximum operations
* `display.c` — Tree display and memory cleanup
* `Makefile` — Build and clean commands

## Requirements

* GCC compiler
* Linux or WSL environment
* GNU Make

## Build

Run the following command in the project directory:

```sh
make
```

Alternatively, compile directly:

```sh
gcc -Wall -Wextra -Werror -std=c11 main.c insert.c delete.c search.c min_max.c display.c -o rbt
```

## Run

```sh
./rbt
```

Follow the menu to perform tree operations. Select option `9` to exit.

## Display Format

The tree is displayed in in-order traversal using the format `(value:COLOR)`, where `COLOR` is `RED` or `BLACK`.

## Clean Build Files

```sh
make clean
```