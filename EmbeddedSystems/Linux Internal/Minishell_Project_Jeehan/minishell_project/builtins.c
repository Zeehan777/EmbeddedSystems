#include "main.h"

int is_builtin(const char *command)
{
    return command &&
           (!strcmp(command, "echo") ||
            !strcmp(command, "cd") ||
            !strcmp(command, "pwd") ||
            !strcmp(command, "exit") ||
            !strcmp(command, "jobs") ||
            !strcmp(command, "fg") ||
            !strcmp(command, "bg"));
}

int run_builtin(char **argv, int argc)
{
    if (argc == 0)
        return 0;

    if (!strcmp(argv[0], "exit"))
        exit(last_status);

    if (!strcmp(argv[0], "echo"))
    {
        if (argc == 2 && !strcmp(argv[1], "$?"))
            printf("%d\n", last_status);
        else if (argc == 2 && !strcmp(argv[1], "$$"))
            printf("%d\n", (int)getpid());
        else if (argc == 2 && !strcmp(argv[1], "$SHELL"))
            printf("%s\n", shell_path);
        else
        {
            for (int i = 1; i < argc; i++)
            {
                if (i > 1) putchar(' ');
                printf("%s", argv[i]);
            }
            putchar('\n');
        }
        return 0;
    }

    if (!strcmp(argv[0], "pwd"))
    {
        char cwd[PATH_MAX];
        if (!getcwd(cwd, sizeof(cwd)))
        {
            perror("pwd");
            return 1;
        }
        printf("%s\n", cwd);
        return 0;
    }

    if (!strcmp(argv[0], "cd"))
    {
        const char *path = (argc > 1) ? argv[1] : getenv("HOME");
        if (!path)
        {
            fprintf(stderr, "cd: HOME not set\n");
            return 1;
        }

        if (chdir(path) == -1)
        {
            perror("cd");
            return 1;
        }
        return 0;
    }

    if (!strcmp(argv[0], "jobs"))
        return builtin_jobs(argv, argc);

    if (!strcmp(argv[0], "fg"))
        return builtin_fg(argv, argc);

    if (!strcmp(argv[0], "bg"))
        return builtin_bg(argv, argc);

    return 127;
}
