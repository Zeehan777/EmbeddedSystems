#include "main.h"

void copy_change(char *prompt, char *input_string)
{
    if (strncmp(input_string, "PS1=", 4) == 0 && input_string[4] != ' ')
    {
        strncpy(prompt, input_string + 4, INPUT_SIZE - 1);
        prompt[INPUT_SIZE - 1] = '\0';
    }
}

static int is_blank(const char *s)
{
    while (*s)
    {
        if (*s != ' ' && *s != '\t' && *s != '\n')
            return 0;
        s++;
    }
    return 1;
}

static int strip_background(char *input)
{
    int len = (int)strlen(input);

    while (len > 0 && (input[len - 1] == ' ' || input[len - 1] == '\t'))
        input[--len] = '\0';

    if (len > 0 && input[len - 1] == '&')
    {
        input[--len] = '\0';
        while (len > 0 && (input[len - 1] == ' ' || input[len - 1] == '\t'))
            input[--len] = '\0';
        return 1;
    }

    return 0;
}

void scan_input(char *prompt, char *input_string)
{
    char *command;
    int background;

    while (1)
    {
        update_jobs();

        printf(ANSI_COLOUR_BLUE "%s> " ANSI_COLOUR_GREEN, prompt);
        fflush(stdout);

        if (!fgets(input_string, INPUT_SIZE, stdin))
{
    if (errno == EINTR)
    {
        clearerr(stdin);
        printf("\n");
        continue;
    }

    printf("\n");
    break;
}

        input_string[strcspn(input_string, "\n")] = '\0';

        if (is_blank(input_string))
            continue;

        /* PS1 must have no whitespace around '='. */
        if (strncmp(input_string, "PS1=", 4) == 0)
        {
            if (input_string[4] != ' ')
            {
                copy_change(prompt, input_string);
                last_status = 0;
                continue;
            }
        }

        command = get_command(input_string);

        if (command[0] == '\0')
            continue;

        background = strip_background(input_string);

        /*
         * Pipe commands are dynamically split into processes.
         */
        if (strchr(input_string, '|') != NULL)
        {
            last_status = execute_pipeline(input_string, background);
            continue;
        }

        /*
         * Builtins are executed in the shell process so cd/exit work.
         */
        if (is_builtin(command))
        {
            char temp[INPUT_SIZE];
            char *argv[MAX_ARGS];
            int argc = 0;

            strncpy(temp, input_string, sizeof(temp) - 1);
            temp[sizeof(temp) - 1] = '\0';

            if (parse_command(temp, argv, &argc) != 0)
            {
                last_status = 2;
                continue;
            }

            if (!strcmp(command, "exit"))
            {
                execute_internal_command(input_string);
                continue;
            }

            if (!strcmp(command, "echo"))
            {
                echo(input_string, last_status);
                last_status = 0;
            }
            else
            {
                execute_internal_command(input_string);
            }
            continue;
        }

        if (check_command_type(command) == EXTERNAL)
        {
            last_status = execute_line(input_string, background);
        }
        else
        {
            printf("%s: command not found\n", command);
            last_status = 127;
        }
    }
}
