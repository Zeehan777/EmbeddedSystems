#include "text_editor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void clear_lines(TextEditor *editor)
{
    Line *line = editor->head;
    while (line) {
        Line *next = line->next;
        free(line->text);
        free(line);
        line = next;
    }
    editor->head = editor->tail = editor->cursor = NULL;
    editor->cursor_line = 1;
    editor->cursor_col = 0;
}

int editor_open_file(TextEditor *editor, const char *path)
{
    FILE *fp = fopen(path, "r");
    if (!fp) {
        perror("open");
        return -1;
    }
    TextEditor temp;
    memset(&temp, 0, sizeof(temp));
    char *linebuf = NULL;
    size_t cap = 0;
    ssize_t nread;
    while ((nread = getline(&linebuf, &cap, fp)) != -1) {
        if (nread > 0 && linebuf[nread - 1] == '\n') linebuf[nread - 1] = '\0';
        Line *node = malloc(sizeof(*node));
        if (!node) { free(linebuf); fclose(fp); clear_lines(&temp); return -1; }
        node->text = malloc(strlen(linebuf) + 1);
        if (!node->text) { free(node); free(linebuf); fclose(fp); clear_lines(&temp); return -1; }
        strcpy(node->text, linebuf);
        node->prev = temp.tail;
        node->next = NULL;
        if (temp.tail) temp.tail->next = node;
        else temp.head = node;
        temp.tail = node;
    }
    free(linebuf);
    fclose(fp);
    if (!temp.head) {
        temp.head = temp.tail = malloc(sizeof(Line));
        if (!temp.head) return -1;
        temp.head->text = malloc(1);
        if (!temp.head->text) { free(temp.head); return -1; }
        temp.head->text[0] = '\0';
        temp.head->prev = temp.head->next = NULL;
    }
    clear_lines(editor);
    editor->head = temp.head;
    editor->tail = temp.tail;
    editor->cursor = editor->head;
    editor->cursor_line = 1;
    editor->cursor_col = 0;
    strncpy(editor->current_file, path, PATH_SIZE - 1);
    editor->current_file[PATH_SIZE - 1] = '\0';
    editor->modified = 0;
    return 0;
}

int editor_save_file(TextEditor *editor, const char *path)
{
    FILE *fp = fopen(path, "w");
    if (!fp) { perror("save"); return -1; }
    for (Line *line = editor->head; line; line = line->next) {
        if (fputs(line->text, fp) == EOF || (line->next && fputc('\n', fp) == EOF)) {
            fclose(fp);
            return -1;
        }
    }
    if (fclose(fp) != 0) return -1;
    strncpy(editor->current_file, path, PATH_SIZE - 1);
    editor->current_file[PATH_SIZE - 1] = '\0';
    editor->modified = 0;
    return 0;
}

void editor_close_file(TextEditor *editor)
{
    clear_lines(editor);
    Line *line = malloc(sizeof(*line));
    if (line) {
        line->text = malloc(1);
        if (line->text) {
            line->text[0] = '\0';
            line->prev = line->next = NULL;
            editor->head = editor->tail = editor->cursor = line;
        } else free(line);
    }
    editor->cursor_line = 1;
    editor->cursor_col = 0;
    editor->current_file[0] = '\0';
    editor->modified = 0;
}
