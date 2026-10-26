
#include "text_editor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>

static char *duplicate_string(const char *text)
{
    if (!text)
        return NULL;

    size_t len = strlen(text);

    if (len == SIZE_MAX)
        return NULL;

    char *copy = malloc(len + 1);

    if (!copy)
        return NULL;

    memcpy(copy, text, len + 1);
    return copy;
}

static Line *new_line(const char *text)
{
    Line *line = malloc(sizeof(*line));

    if (!line)
        return NULL;

    line->text = duplicate_string(text ? text : "");

    if (!line->text) {
        free(line);
        return NULL;
    }

    line->prev = NULL;
    line->next = NULL;

    return line;
}

static void unlink_line(TextEditor *editor, Line *line)
{
    if (line->prev)
        line->prev->next = line->next;
    else
        editor->head = line->next;

    if (line->next)
        line->next->prev = line->prev;
    else
        editor->tail = line->prev;

    free(line->text);
    free(line);
}

static int ensure_line(TextEditor *editor)
{
    if (!editor)
        return -1;

    if (editor->head)
        return 0;

    Line *line = new_line("");

    if (!line)
        return -1;

    editor->head = line;
    editor->tail = line;
    editor->cursor = line;
    editor->cursor_line = 1;
    editor->cursor_col = 0;

    return 0;
}

Line *editor_line_at(TextEditor *editor, size_t line_number)
{
    if (!editor || line_number == 0)
        return NULL;

    Line *line;

    if (line_number <= editor_line_count(editor) / 2 + 1) {
        line = editor->head;

        for (size_t i = 1; line && i < line_number; i++)
            line = line->next;
    } else {
        line = editor->tail;

        size_t current = editor_line_count(editor);

        while (line && current > line_number) {
            line = line->prev;
            current--;
        }
    }

    return line;
}

size_t editor_line_count(const TextEditor *editor)
{
    size_t count = 0;

    if (!editor)
        return 0;

    for (Line *line = editor->head; line; line = line->next)
        count++;

    return count;
}

size_t editor_line_length(const Line *line)
{
    if (!line || !line->text)
        return 0;

    return strlen(line->text);
}

void editor_init(TextEditor *editor)
{
    if (!editor)
        return;

    memset(editor, 0, sizeof(*editor));

    Line *line = new_line("");

    if (!line)
        return;

    editor->head = line;
    editor->tail = line;
    editor->cursor = line;
    editor->cursor_line = 1;
    editor->cursor_col = 0;
    editor->modified = 0;
}

void editor_destroy(TextEditor *editor)
{
    if (!editor)
        return;

    Line *line = editor->head;

    while (line) {
        Line *next = line->next;
        free(line->text);
        free(line);
        line = next;
    }

    free(editor->clipboard);
    memset(editor, 0, sizeof(*editor));
}

int editor_insert(TextEditor *editor, const char *text, History *history)
{
    if (!editor || !text || ensure_line(editor) != 0)
        return -1;

    Line *line = editor_line_at(editor, editor->cursor_line);

    if (!line)
        return -1;

    size_t len = strlen(text);
    size_t old_len = strlen(line->text);

    if (len > SIZE_MAX - old_len - 1)
        return -1;

    if (editor->cursor_col > old_len)
        editor->cursor_col = old_len;

    char *combined = malloc(old_len + len + 1);

    if (!combined)
        return -1;

    memcpy(combined, line->text, editor->cursor_col);
    memcpy(combined + editor->cursor_col, text, len);
    memcpy(combined + editor->cursor_col + len,
           line->text + editor->cursor_col,
           old_len - editor->cursor_col + 1);

    if (history_record(history, ACTION_INSERT, editor->cursor_line,
                       editor->cursor_col, text) != 0) {
        free(combined);
        return -1;
    }

    free(line->text);
    line->text = combined;

    editor->cursor_col += len;
    editor->cursor = line;
    editor->modified = 1;

    history_clear_redo(history);

    return 0;
}

int editor_insert_new_line(TextEditor *editor, const char *text,
                           History *history)
{
    if (!editor || !text || ensure_line(editor) != 0)
        return -1;

    Line *current = editor_line_at(editor, editor->cursor_line);

    if (!current)
        return -1;

    Line *line = new_line(text);

    if (!line)
        return -1;

    size_t original_line = editor->cursor_line;
    size_t original_col = editor->cursor_col;

    if (history_record(history, ACTION_NEWLINE, original_line,
                       original_col, text) != 0) {
        free(line->text);
        free(line);
        return -1;
    }

    line->prev = current;
    line->next = current->next;

    if (current->next)
        current->next->prev = line;
    else
        editor->tail = line;

    current->next = line;

    editor->cursor = line;
    editor->cursor_line = original_line + 1;
    editor->cursor_col = strlen(line->text);
    editor->modified = 1;

    history_clear_redo(history);

    return 0;
}

int editor_delete_chars(TextEditor *editor, size_t count, History *history)
{
    if (!editor)
        return -1;

    Line *line = editor_line_at(editor, editor->cursor_line);

    if (!line)
        return -1;

    size_t len = strlen(line->text);

    if (editor->cursor_col > len)
        editor->cursor_col = len;

    if (count > editor->cursor_col)
        count = editor->cursor_col;

    if (count == 0)
        return 0;

    size_t start = editor->cursor_col - count;

    char *deleted = malloc(count + 1);
    char *updated = malloc(len - count + 1);

    if (!deleted || !updated) {
        free(deleted);
        free(updated);
        return -1;
    }

    memcpy(deleted, line->text + start, count);
    deleted[count] = '\0';

    memcpy(updated, line->text, start);
    strcpy(updated + start, line->text + editor->cursor_col);

    if (history_record(history, ACTION_DELETE, editor->cursor_line,
                       start, deleted) != 0) {
        free(deleted);
        free(updated);
        return -1;
    }

    free(deleted);
    free(line->text);
    line->text = updated;

    editor->cursor_col = start;
    editor->cursor = line;
    editor->modified = 1;

    history_clear_redo(history);

    return 0;
}

int editor_delete_line(TextEditor *editor, History *history)
{
    if (!editor || ensure_line(editor) != 0)
        return -1;

    Line *line = editor_line_at(editor, editor->cursor_line);

    if (!line)
        return -1;

    char *saved_text = duplicate_string(line->text);

    if (!saved_text)
        return -1;

    if (history_record(history, ACTION_DELETE_LINE, editor->cursor_line,
                       0, saved_text) != 0) {
        free(saved_text);
        return -1;
    }

    free(saved_text);

    if (line->prev)
        editor->cursor = line->prev;
    else
        editor->cursor = line->next;

    if (line == editor->head && line == editor->tail) {
        char *empty = duplicate_string("");

        if (!empty)
            return -1;

        free(line->text);
        line->text = empty;
        editor->cursor = line;
        editor->cursor_line = 1;
        editor->cursor_col = 0;
    } else {
        size_t new_number = line->next
                                ? editor->cursor_line
                                : editor->cursor_line - 1;

        unlink_line(editor, line);

        editor->cursor_line = new_number;
        editor->cursor_col = 0;
    }

    editor->modified = 1;
    history_clear_redo(history);

    return 0;
}

void editor_move_left(TextEditor *editor)
{
    if (!editor)
        return;

    if (editor->cursor_col > 0) {
        editor->cursor_col--;
    } else if (editor->cursor_line > 1) {
        editor->cursor_line--;

        Line *line = editor_line_at(editor, editor->cursor_line);
        editor->cursor_col = editor_line_length(line);
    }

    editor->cursor = editor_line_at(editor, editor->cursor_line);
}

void editor_move_right(TextEditor *editor)
{
    if (!editor)
        return;

    Line *line = editor_line_at(editor, editor->cursor_line);

    if (line && editor->cursor_col < strlen(line->text)) {
        editor->cursor_col++;
    } else if (editor->cursor_line < editor_line_count(editor)) {
        editor->cursor_line++;
        editor->cursor_col = 0;
    }

    editor->cursor = editor_line_at(editor, editor->cursor_line);
}

void editor_move_up(TextEditor *editor)
{
    if (!editor)
        return;

    if (editor->cursor_line > 1)
        editor->cursor_line--;

    Line *line = editor_line_at(editor, editor->cursor_line);

    if (editor->cursor_col > editor_line_length(line))
        editor->cursor_col = editor_line_length(line);

    editor->cursor = line;
}

void editor_move_down(TextEditor *editor)
{
    if (!editor)
        return;

    if (editor->cursor_line < editor_line_count(editor))
        editor->cursor_line++;

    Line *line = editor_line_at(editor, editor->cursor_line);

    if (editor->cursor_col > editor_line_length(line))
        editor->cursor_col = editor_line_length(line);

    editor->cursor = line;
}

void editor_home(TextEditor *editor)
{
    if (!editor)
        return;

    editor->cursor_col = 0;
    editor->cursor = editor_line_at(editor, editor->cursor_line);
}

void editor_end(TextEditor *editor)
{
    if (!editor)
        return;

    Line *line = editor_line_at(editor, editor->cursor_line);

    editor->cursor_col = editor_line_length(line);
    editor->cursor = line;
}

void editor_top(TextEditor *editor)
{
    if (!editor)
        return;

    editor->cursor_line = 1;
    editor->cursor_col = 0;
    editor->cursor = editor->head;
}

void editor_bottom(TextEditor *editor)
{
    if (!editor)
        return;

    editor->cursor_line = editor_line_count(editor);
    editor->cursor = editor->tail;
    editor->cursor_col = editor_line_length(editor->tail);
}

int editor_copy_line(TextEditor *editor)
{
    if (!editor)
        return -1;

    Line *line = editor_line_at(editor, editor->cursor_line);

    if (!line)
        return -1;

    char *copy = duplicate_string(line->text);

    if (!copy)
        return -1;

    free(editor->clipboard);
    editor->clipboard = copy;

    return 0;
}

int editor_cut_line(TextEditor *editor, History *history)
{
    if (editor_copy_line(editor) != 0)
        return -1;

    return editor_delete_line(editor, history);
}

int editor_paste(TextEditor *editor, History *history)
{
    if (!editor || !editor->clipboard)
        return -1;

    return editor_insert(editor, editor->clipboard, history);
}

int editor_find(TextEditor *editor, const char *needle)
{
    if (!editor || !needle || !*needle)
        return -1;

    int matches = 0;
    size_t line_no = 1;

    for (Line *line = editor->head; line; line = line->next, line_no++) {
        char *p = line->text;

        while ((p = strstr(p, needle)) != NULL) {
            printf("Found at Line %zu, Column %zu\n",
                   line_no, (size_t)(p - line->text));
            matches++;
            p++;
        }
    }

    printf("Search completed: %d match(es).\n", matches);

    return matches;
}

int editor_replace(TextEditor *editor, const char *needle,
                   const char *replacement)
{
    if (!editor || !needle || !*needle || !replacement)
        return -1;

    size_t nlen = strlen(needle);
    size_t rlen = strlen(replacement);
    int count = 0;

    for (Line *line = editor->head; line; line = line->next) {
        char *p = line->text;

        while ((p = strstr(p, needle)) != NULL) {
            size_t oldlen = strlen(line->text);
            size_t prefix = (size_t)(p - line->text);
            size_t suffix = oldlen - prefix - nlen;

            if (rlen > nlen &&
                oldlen > SIZE_MAX - (rlen - nlen) - 1)
                return -1;

            size_t newlen = oldlen - nlen + rlen;
            char *updated = malloc(newlen + 1);

            if (!updated)
                return -1;

            memcpy(updated, line->text, prefix);
            memcpy(updated + prefix, replacement, rlen);
            memcpy(updated + prefix + rlen, p + nlen, suffix + 1);

            free(line->text);
            line->text = updated;

            p = line->text + prefix + rlen;
            count++;
        }
    }

    if (count)
        editor->modified = 1;

    return count;
}