
#include "text_editor.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static char *duplicate_text(const char *text)
{
    if (!text)
        return NULL;

    size_t len = strlen(text);
    char *copy = malloc(len + 1);

    if (!copy)
        return NULL;

    memcpy(copy, text, len + 1);
    return copy;
}

static int stack_push(ActionStack *stack, Action action)
{
    if (!stack)
        return -1;

    if (stack->size == stack->capacity) {
        size_t new_capacity = stack->capacity ? stack->capacity * 2 : 8;

        if (new_capacity < stack->capacity ||
            new_capacity > SIZE_MAX / sizeof(Action))
            return -1;

        Action *items = realloc(stack->items,
                                new_capacity * sizeof(Action));

        if (!items)
            return -1;

        stack->items = items;
        stack->capacity = new_capacity;
    }

    stack->items[stack->size++] = action;
    return 0;
}

static int stack_pop(ActionStack *stack, Action *action)
{
    if (!stack || !action || stack->size == 0)
        return -1;

    *action = stack->items[--stack->size];
    return 0;
}

static void action_free(Action *action)
{
    if (!action)
        return;

    free(action->text);
    action->text = NULL;
}

static void stack_clear(ActionStack *stack)
{
    if (!stack)
        return;

    while (stack->size > 0)
        action_free(&stack->items[--stack->size]);
}

void history_init(History *history)
{
    if (!history)
        return;

    memset(history, 0, sizeof(*history));
}

void history_destroy(History *history)
{
    if (!history)
        return;

    stack_clear(&history->undo);
    stack_clear(&history->redo);

    free(history->undo.items);
    free(history->redo.items);

    memset(history, 0, sizeof(*history));
}

void history_clear_redo(History *history)
{
    if (!history)
        return;

    stack_clear(&history->redo);
}

int history_record(History *history, ActionType type,
                   size_t line, size_t col, const char *text)
{
    if (!history || !text)
        return -1;

    Action action;
    action.type = type;
    action.line = line;
    action.col = col;
    action.text = duplicate_text(text);

    if (!action.text)
        return -1;

    if (stack_push(&history->undo, action) != 0) {
        action_free(&action);
        return -1;
    }

    return 0;
}

static int raw_insert(TextEditor *editor, size_t line_number,
                      size_t col, const char *text)
{
    if (!editor || !text)
        return -1;

    Line *line = editor_line_at(editor, line_number);

    if (!line)
        return -1;

    size_t old_len = strlen(line->text);
    size_t insert_len = strlen(text);

    if (col > old_len || insert_len > SIZE_MAX - old_len - 1)
        return -1;

    char *updated = malloc(old_len + insert_len + 1);

    if (!updated)
        return -1;

    memcpy(updated, line->text, col);
    memcpy(updated + col, text, insert_len);
    memcpy(updated + col + insert_len,
           line->text + col, old_len - col + 1);

    free(line->text);
    line->text = updated;

    editor->cursor = line;
    editor->cursor_line = line_number;
    editor->cursor_col = col + insert_len;

    return 0;
}

static int raw_delete(TextEditor *editor, size_t line_number,
                      size_t col, size_t count)
{
    if (!editor)
        return -1;

    Line *line = editor_line_at(editor, line_number);

    if (!line)
        return -1;

    size_t len = strlen(line->text);

    if (col > len)
        return -1;

    if (count > len - col)
        count = len - col;

    if (count > 0) {
        memmove(line->text + col,
                line->text + col + count,
                len - col - count + 1);
    }

    editor->cursor = line;
    editor->cursor_line = line_number;
    editor->cursor_col = col;

    return 0;
}

static void unlink_and_free_line(TextEditor *editor, Line *line)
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

static int apply_action(TextEditor *editor, const Action *action,
                        int undo)
{
    if (!editor || !action)
        return -1;

    if (action->type == ACTION_INSERT) {
        size_t len = strlen(action->text);

        if (undo) {
            if (raw_delete(editor, action->line,
                           action->col, len) != 0)
                return -1;

            editor->cursor_col = action->col;
        } else {
            if (raw_insert(editor, action->line,
                           action->col, action->text) != 0)
                return -1;
        }

        editor->cursor = editor_line_at(editor, action->line);
        editor->cursor_line = action->line;
        return 0;
    }

    if (action->type == ACTION_DELETE) {
        size_t len = strlen(action->text);

        if (undo) {
            if (raw_insert(editor, action->line,
                           action->col, action->text) != 0)
                return -1;

            editor->cursor_col = action->col + len;
        } else {
            if (raw_delete(editor, action->line,
                           action->col, len) != 0)
                return -1;
        }

        editor->cursor = editor_line_at(editor, action->line);
        editor->cursor_line = action->line;
        return 0;
    }

    if (action->type == ACTION_NEWLINE) {
        size_t new_line_number = action->line + 1;

        if (undo) {
            Line *line = editor_line_at(editor, new_line_number);

            if (!line || (line == editor->head && line == editor->tail))
                return -1;
            unlink_and_free_line(editor, line);

            editor->cursor = editor_line_at(editor, action->line);
            editor->cursor_line = action->line;
            editor->cursor_col = action->col;
            return 0;
        }

        Line *current = editor_line_at(editor, action->line);

        if (!current)
            return -1;

        Line *line = malloc(sizeof(*line));

        if (!line)
            return -1;

        line->text = duplicate_text(action->text);

        if (!line->text) {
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
        editor->cursor_line = new_line_number;
        editor->cursor_col = strlen(line->text);
        return 0;
    }

    if (action->type == ACTION_DELETE_LINE) {
        if (undo) {
            if (editor->head == editor->tail &&
                editor->head &&
                editor->head->text[0] == '\0') {
                char *restored = duplicate_text(action->text);

                if (!restored)
                    return -1;

                free(editor->head->text);
                editor->head->text = restored;

                editor->cursor = editor->head;
                editor->cursor_line = 1;
                editor->cursor_col = 0;
                return 0;
            }

            Line *new_line = malloc(sizeof(*new_line));

            if (!new_line)
                return -1;

            new_line->text = duplicate_text(action->text);

            if (!new_line->text) {
                free(new_line);
                return -1;
            }

            if (action->line <= 1) {
                new_line->prev = NULL;
                new_line->next = editor->head;

                if (editor->head)
                    editor->head->prev = new_line;
                else
                    editor->tail = new_line;

                editor->head = new_line;
            } else {
                Line *previous = editor_line_at(editor, action->line - 1);

                if (!previous) {
                    free(new_line->text);
                    free(new_line);
                    return -1;
                }

                new_line->prev = previous;
                new_line->next = previous->next;

                if (previous->next)
                    previous->next->prev = new_line;
                else
                    editor->tail = new_line;

                previous->next = new_line;
            }

            editor->cursor = new_line;
            editor->cursor_line = action->line;
            editor->cursor_col = 0;
            return 0;
        }

        Line *line = editor_line_at(editor, action->line);

        if (!line)
            return -1;

        if (line == editor->head && line == editor->tail) {
            char *empty = duplicate_text("");

            if (!empty)
                return -1;

            free(line->text);
            line->text = empty;

            editor->cursor = line;
            editor->cursor_line = 1;
            editor->cursor_col = 0;
            return 0;
        }

        Line *next_cursor = line->next ? line->next : line->prev;

        unlink_and_free_line(editor, line);

        size_t count = editor_line_count(editor);

        if (action->line > count)
            editor->cursor_line = count;
        else
            editor->cursor_line = action->line;

        editor->cursor = next_cursor;
        editor->cursor_col = 0;
        return 0;
    }

    return -1;
}

static int transfer_history(TextEditor *editor, ActionStack *from,
                            ActionStack *to, int undo)
{
    Action action;

    if (stack_pop(from, &action) != 0)
        return -1;

    if (apply_action(editor, &action, undo) != 0) {
        if (stack_push(from, action) != 0)
            action_free(&action);

        return -1;
    }

    if (stack_push(to, action) != 0) {
        apply_action(editor, &action, !undo);

        if (stack_push(from, action) != 0)
            action_free(&action);

        return -1;
    }

    editor->modified = 1;
    return 0;
}

int history_undo(TextEditor *editor, History *history)
{
    if (!editor || !history)
        return -1;

    return transfer_history(editor, &history->undo, &history->redo, 1);
}

int history_redo(TextEditor *editor, History *history)
{
    if (!editor || !history)
        return -1;

    return transfer_history(editor, &history->redo, &history->undo, 0);
}