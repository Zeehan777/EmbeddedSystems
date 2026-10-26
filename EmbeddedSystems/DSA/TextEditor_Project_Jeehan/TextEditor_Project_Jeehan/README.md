# Text Editor in C

A console-based text editor implemented in C using a doubly linked list for line storage and dynamically allocated stacks for undo/redo history.

## Features

- Insert text at the cursor or create a new line
- Delete characters and entire lines
- Navigate through lines and columns
- Copy, cut, and paste line text
- Search for text and replace occurrences
- Open and save text files
- Undo and redo supported editing operations
- Display text and cursor position

## Build

Compile the project using:

```sh
make
```

The Makefile uses GCC with C11 and strict compiler warnings.

Alternatively, compile directly:

```sh
gcc -Wall -Wextra -Werror -std=c11 -D_POSIX_C_SOURCE=200809L \
  text_editor.c text_ops.c file_ops.c curser_navigations.c \
  display_search.c redo_undo.c -o text_editor
```

## Run

```sh
./text_editor
```

Type `help` inside the editor to display the available commands.

## Commands

- `insert <text>`: insert text at the cursor
- `insert`: prompt for text and create a new line after the current line
- `delete <count>`: delete characters before the cursor
- `delete-line`: delete the current line
- `left`, `right`, `up`, `down`: move the cursor
- `home`, `end`, `top`, `bottom`: navigate to line or file boundaries
- `copy`, `cut`, `paste`: perform line clipboard operations
- `find "text"`: search for text
- `replace "old" "new"`: replace matching text
- `open <file>`: open a text file
- `save <file>`: save to the specified file
- `save`: save to the currently open file
- `close`: clear the current buffer
- `undo`, `redo`: reverse or reapply supported editing operations
- `print`: display the buffer
- `cursor`: display cursor position
- `help`: display available commands
- `exit`: exit the editor

## Notes

This is a teaching project with a command-line interface, not a full-screen editor. Each command is entered on a separate line. Text is stored as separate linked-list nodes for each line.

Undo/redo supports the editing operations implemented in the history module. Search/replace and clipboard changes are not currently included in the undo history.
