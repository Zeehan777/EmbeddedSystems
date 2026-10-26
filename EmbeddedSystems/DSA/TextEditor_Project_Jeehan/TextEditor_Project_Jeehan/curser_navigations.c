
#include "text_editor.h"

void editor_start_file(TextEditor *editor)
{
    if (!editor)
        return;

    editor->cursor_line = 1;
    editor->cursor_col = 0;
    editor->cursor = editor->head;
}

void editor_end_file(TextEditor *editor)
{
    if (!editor)
        return;

    editor->cursor_line = editor_line_count(editor);
    editor->cursor = editor->tail;
    editor->cursor_col = editor_line_length(editor->tail);
}