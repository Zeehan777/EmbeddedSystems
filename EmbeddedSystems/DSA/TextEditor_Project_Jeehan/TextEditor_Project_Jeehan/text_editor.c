
#define _POSIX_C_SOURCE 200809L
#include "text_editor.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void trim_newline(char *s)
{
    size_t n = strlen(s);

    while (n && (s[n - 1] == '\n' || s[n - 1] == '\r'))
        s[--n] = '\0';
}

static char *skip_spaces(char *s)
{
    while (*s && isspace((unsigned char)*s))
        s++;

    return s;
}

static int parse_size(const char *s, size_t *out)
{
    char *end;
    unsigned long long v;

    if (!s || !*s || *s == '-')
        return -1;

    v = strtoull(s, &end, 10);

    if (*end != '\0')
        return -1;

    *out = (size_t)v;

    return 0;
}

static int parse_two_quoted(char *s, char **first, char **second)
{
    s = skip_spaces(s);

    if (*s != '"')
        return -1;

    s++;
    *first = s;

    char *end = strchr(s, '"');

    if (!end)
        return -1;

    *end = '\0';
    s = skip_spaces(end + 1);

    if (*s != '"')
        return -1;

    s++;
    *second = s;

    end = strchr(s, '"');

    if (!end)
        return -1;

    *end = '\0';

    return 0;
}

void print_help(void)
{
    puts("Commands:");
    puts("  insert <text>          Insert text at cursor");
    puts("  insert                 Create a new line after the current line");
    puts("  delete <count>         Delete characters from cursor");
    puts("  delete-line            Delete current line");
    puts("  left | right | up | down");
    puts("  home | end | top | bottom");
    puts("  copy | cut | paste     Copy/cut/paste the current line text");
    puts("  find \"text\"            Search for text");
    puts("  replace \"old\" \"new\"    Replace all matches");
    puts("  open <file> | save [file] | close");
    puts("  undo | redo | print | cursor | help | exit");
}

int main(void)
{
    TextEditor editor;
    History history;
    char input[INPUT_SIZE];

    editor_init(&editor);
    history_init(&history);

    puts("TEXT EDITOR v1.0");
    puts("Type 'help' for commands.");

    while (1) {
        printf("editor> ");
        fflush(stdout);

        if (!fgets(input, sizeof(input), stdin))
            break;

        trim_newline(input);

        char *cmd = skip_spaces(input);

        if (!*cmd)
            continue;

        char *arg = strchr(cmd, ' ');

        if (arg) {
            *arg++ = '\0';
            arg = skip_spaces(arg);
        } else {
            arg = cmd + strlen(cmd);
        }

        if (strcmp(cmd, "exit") == 0 || strcmp(cmd, "quit") == 0)
            break;
        else if (strcmp(cmd, "help") == 0)
            print_help();
        else if (strcmp(cmd, "print") == 0)
            editor_print(&editor);
        else if (strcmp(cmd, "cursor") == 0)
            editor_show_cursor(&editor);
        else if (strcmp(cmd, "left") == 0)
            editor_move_left(&editor);
        else if (strcmp(cmd, "right") == 0)
            editor_move_right(&editor);
        else if (strcmp(cmd, "up") == 0)
            editor_move_up(&editor);
        else if (strcmp(cmd, "down") == 0)
            editor_move_down(&editor);
        else if (strcmp(cmd, "home") == 0)
            editor_home(&editor);
        else if (strcmp(cmd, "end") == 0)
            editor_end(&editor);
        else if (strcmp(cmd, "top") == 0)
            editor_start_file(&editor);
        else if (strcmp(cmd, "bottom") == 0)
            editor_end_file(&editor);
        else if (strcmp(cmd, "insert") == 0) {
            if (!*arg) {
                char line[INPUT_SIZE];

                printf("Text for new line: ");
                fflush(stdout);

                if (!fgets(line, sizeof(line), stdin))
                    continue;

                trim_newline(line);

                if (editor_insert_new_line(&editor, line, &history) != 0)
                    puts("Insert failed.");
                else
                    puts("New line inserted.");
            } else if (strchr(arg, '\n')) {
                puts("Newlines are not accepted in insert text.");
            } else if (editor_insert(&editor, arg, &history) == 0) {
                puts("Text inserted.");
            } else {
                puts("Insert failed.");
            }
        }
        else if (strcmp(cmd, "delete") == 0) {
            size_t count;

            if (parse_size(arg, &count) != 0)
                puts("Usage: delete <non-negative-count>");
            else if (editor_delete_chars(&editor, count, &history) == 0)
                puts("Delete completed.");
            else
                puts("Delete failed.");
        }
        else if (strcmp(cmd, "delete-line") == 0) {
            puts(editor_delete_line(&editor, &history) == 0
                     ? "Line deleted."
                     : "Delete line failed.");
        }
        else if (strcmp(cmd, "undo") == 0) {
            puts(history_undo(&editor, &history) == 0
                     ? "Undo completed."
                     : "Nothing to undo.");
        }
        else if (strcmp(cmd, "redo") == 0) {
            puts(history_redo(&editor, &history) == 0
                     ? "Redo completed."
                     : "Nothing to redo.");
        }
        else if (strcmp(cmd, "copy") == 0) {
            puts(editor_copy_line(&editor) == 0
                     ? "Line copied."
                     : "Copy failed.");
        }
        else if (strcmp(cmd, "cut") == 0) {
            puts(editor_cut_line(&editor, &history) == 0
                     ? "Line cut."
                     : "Cut failed.");
        }
        else if (strcmp(cmd, "paste") == 0) {
            puts(editor_paste(&editor, &history) == 0
                     ? "Clipboard inserted at cursor."
                     : "Nothing to paste or paste failed.");
        }
        else if (strcmp(cmd, "find") == 0) {
            char *needle = arg;

            if (*needle == '"') {
                needle++;
                char *e = strrchr(needle, '"');

                if (e)
                    *e = '\0';
            }

            if (editor_find(&editor, needle) < 0)
                puts("Usage: find \"text\"");
        }
        else if (strcmp(cmd, "replace") == 0) {
            char *old_text;
            char *new_text;

            if (parse_two_quoted(arg, &old_text, &new_text) != 0) {
                puts("Usage: replace \"old\" \"new\"");
            } else {
                int n = editor_replace(&editor, old_text, new_text);

                if (n < 0)
                    puts("Replace failed.");
                else
                    printf("Replaced %d occurrence(s). Note: replace is not currently part of undo history.\n",
                           n);
            }
        }
        else if (strcmp(cmd, "open") == 0) {
            if (!*arg)
                puts("Usage: open <file>");
            else if (editor_open_file(&editor, arg) == 0)
                printf("Opened %s.\n", arg);
            else
                puts("Open failed.");
        }
        else if (strcmp(cmd, "save") == 0) {
            const char *path = *arg ? arg : editor.current_file;

            if (!*path)
                puts("Usage: save <file> (no current filename)");
            else if (editor_save_file(&editor, path) == 0)
                printf("Saved %s.\n", path);
            else
                puts("Save failed.");
        }
        else if (strcmp(cmd, "close") == 0) {
            editor_close_file(&editor);
            puts("Buffer cleared.");
        }
        else {
            printf("Unknown command: %s (type help)\n", cmd);
        }
    }

    history_destroy(&history);
    editor_destroy(&editor);

    puts("Goodbye.");

    return 0;
}