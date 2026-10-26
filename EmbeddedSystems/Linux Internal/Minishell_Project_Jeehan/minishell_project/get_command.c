#include "main.h"

char *get_command(char *input_string)
{
    static char command[INPUT_SIZE];
    int i = 0;

    memset(command, 0, sizeof(command));

    while (*input_string == ' ' || *input_string == '\t')
        input_string++;

    while (*input_string != ' ' && *input_string != '\t' &&
           *input_string != '\0' && *input_string != '\n')
    {
        if (i < (int)sizeof(command) - 1)
            command[i++] = *input_string;
        input_string++;
    }

    command[i] = '\0';
    return command;
}
