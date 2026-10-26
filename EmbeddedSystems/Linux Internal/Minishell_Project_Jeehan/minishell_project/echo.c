#include "main.h"

void echo(char *input_string, int status)
{
    char *p = input_string + 4;
    while (*p == ' ')
        p++;

    if (strcmp(p, "$?") == 0)
        printf("%d\n", status);
    else if (strcmp(p, "$$") == 0)
        printf("%d\n", (int)getpid());
    else if (strcmp(p, "$SHELL") == 0)
        printf("%s\n", shell_path);
    else
        printf("%s\n", p);
}
