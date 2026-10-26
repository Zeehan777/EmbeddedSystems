#include "main.h"

int parse_command(char *text, char **argv, int *argc)
{
    char *p = text;
    int n = 0;

    while (*p && n < MAX_ARGS - 1)
    {
        while (*p == ' ' || *p == '\t')
            p++;

        if (*p == '\0')
            break;

        if (*p == '\'' || *p == '"')
        {
            char quote = *p++;
            argv[n++] = p;

            while (*p && *p != quote)
                p++;

            if (*p == quote)
                *p++ = '\0';
            else
            {
                fprintf(stderr, "msh: unmatched quote\n");
                argv[n] = NULL;
                *argc = n;
                return -1;
            }
        }
        else
        {
            argv[n++] = p;
            while (*p && *p != ' ' && *p != '\t')
                p++;

            if (*p)
                *p++ = '\0';
        }
    }

    argv[n] = NULL;
    *argc = n;
    return 0;
}
