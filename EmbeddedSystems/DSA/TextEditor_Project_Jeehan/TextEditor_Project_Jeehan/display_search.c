
#include "text_editor.h"

#include <stdio.h>

void editor_print(const TextEditor *editor)
{
    if (!editor) {
        printf("No editor available.\n");
        return;
    }

    const Line *line = editor->head;
    size_t line_number = 1;

    while (line) {
        printf("%zu: %s\n", line_number, line->text ? line->text : "");
        line = line->next;
        line_number++;
    }
}

void editor_show_cursor(const TextEditor *editor)
{
    if (!editor) {
        printf("No editor available.\n");
        return;
    }

    printf("Cursor: Line %zu, Column %zu\n",
           editor->cursor_line, editor->cursor_col);
}