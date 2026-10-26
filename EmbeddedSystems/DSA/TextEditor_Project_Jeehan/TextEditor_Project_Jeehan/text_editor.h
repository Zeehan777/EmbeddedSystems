
#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

#include <stddef.h>

#define INPUT_SIZE 4096
#define PATH_SIZE 1024

typedef struct Line {
    char *text;
    struct Line *prev;
    struct Line *next;
} Line;

typedef struct {
    Line *head;
    Line *tail;
    Line *cursor;
    size_t cursor_line;
    size_t cursor_col;
    char *clipboard;
    char current_file[PATH_SIZE];
    int modified;
} TextEditor;

typedef enum {
    ACTION_INSERT,
    ACTION_DELETE,
    ACTION_NEWLINE,
    ACTION_DELETE_LINE
} ActionType;

typedef struct {
    ActionType type;
    size_t line;
    size_t col;
    char *text;
} Action;

typedef struct {
    Action *items;
    size_t size;
    size_t capacity;
} ActionStack;

typedef struct {
    ActionStack undo;
    ActionStack redo;
} History;

void editor_init(TextEditor *editor);
void editor_destroy(TextEditor *editor);
Line *editor_line_at(TextEditor *editor, size_t line_number);
size_t editor_line_length(const Line *line);
size_t editor_line_count(const TextEditor *editor);

int editor_insert(TextEditor *editor, const char *text, History *history);
int editor_insert_new_line(TextEditor *editor, const char *text, History *history);
int editor_delete_chars(TextEditor *editor, size_t count, History *history);
int editor_delete_line(TextEditor *editor, History *history);

void editor_move_left(TextEditor *editor);
void editor_move_right(TextEditor *editor);
void editor_move_up(TextEditor *editor);
void editor_move_down(TextEditor *editor);
void editor_home(TextEditor *editor);
void editor_end(TextEditor *editor);
void editor_start_file(TextEditor *editor);
void editor_end_file(TextEditor *editor);

void editor_print(const TextEditor *editor);
void editor_show_cursor(const TextEditor *editor);

int editor_copy_line(TextEditor *editor);
int editor_cut_line(TextEditor *editor, History *history);
int editor_paste(TextEditor *editor, History *history);

int editor_find(TextEditor *editor, const char *needle);
int editor_replace(TextEditor *editor, const char *needle, const char *replacement);

int editor_open_file(TextEditor *editor, const char *path);
int editor_save_file(TextEditor *editor, const char *path);
void editor_close_file(TextEditor *editor);

void history_init(History *history);
void history_destroy(History *history);
int history_undo(TextEditor *editor, History *history);
int history_redo(TextEditor *editor, History *history);
void history_clear_redo(History *history);
int history_record(History *history, ActionType type, size_t line, size_t col, const char *text);

void print_help(void);

#endif