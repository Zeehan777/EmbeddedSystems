#include "main.h"

int check_command_type(char *command)
{
    static const char *builtins[] = {
        "echo", "cd", "pwd", "exit", "jobs", "fg", "bg", NULL
    };

    if (command == NULL || command[0] == '\0')
        return NO_COMMAND;

    /* Check built-in commands */
    for (int i = 0; builtins[i]; i++)
    {
        if (strcmp(command, builtins[i]) == 0)
            return BUILDIN;
    }

    /*
     * If the command contains '/', it is a pathname.
     * Check whether it is an executable file directly.
     */
    if (strchr(command, '/') != NULL)
    {
        if (access(command, X_OK) == 0)
            return EXTERNAL;

        return NO_COMMAND;
    }

    /*
     * Search every directory in PATH.
     */
    char *path = getenv("PATH");

    if (path == NULL)
        return NO_COMMAND;

    char *path_copy = strdup(path);

    if (path_copy == NULL)
        return NO_COMMAND;

    char *saveptr = NULL;
    char *dir = strtok_r(path_copy, ":", &saveptr);

    while (dir != NULL)
    {
        char full_path[PATH_MAX];

        if (*dir == '\0')
        {
            /* Empty PATH component means current directory. */
            if (snprintf(full_path, sizeof(full_path),
                         "./%s", command) >= (int)sizeof(full_path))
            {
                dir = strtok_r(NULL, ":", &saveptr);
                continue;
            }
        }
        else
        {
            if (snprintf(full_path, sizeof(full_path),
                         "%s/%s", dir, command) >= (int)sizeof(full_path))
            {
                dir = strtok_r(NULL, ":", &saveptr);
                continue;
            }
        }

        if (access(full_path, X_OK) == 0)
        {
            free(path_copy);
            return EXTERNAL;
        }

        dir = strtok_r(NULL, ":", &saveptr);
    }

    free(path_copy);

    return NO_COMMAND;
}