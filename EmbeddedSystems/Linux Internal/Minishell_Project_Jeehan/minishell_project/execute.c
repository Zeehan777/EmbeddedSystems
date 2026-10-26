#include "main.h"

static int split_pipeline(char *input, char **parts)
{
    int count = 0;
    int quote = 0;
    char *start = input;

    for (char *p = input; ; p++)
    {
        if (*p == '\'' || *p == '"')
        {
            quote = (quote == 0) ? *p :
                    (quote == *p ? 0 : quote);
        }

        if ((*p == '|' && quote == 0) || *p == '\0')
        {
            int is_pipe = (*p == '|');

            if (is_pipe)
                *p = '\0';

            while (*start == ' ' || *start == '\t')
                start++;

            char *end = start + strlen(start);

            while (end > start &&
                   (end[-1] == ' ' || end[-1] == '\t'))
            {
                *--end = '\0';
            }

            if (*start == '\0')
            {
                fprintf(stderr, "msh: invalid null command\n");
                return -1;
            }

            if (count >= MAX_ARGS - 1)
            {
                fprintf(stderr, "msh: too many pipe stages\n");
                return -1;
            }

            parts[count++] = start;

            if (!is_pipe)
                break;

            start = p + 1;
        }
    }

    return count;
}

static void child_exec(char *command)
{
    char *argv[MAX_ARGS];
    int argc = 0;

    if (parse_command(command, argv, &argc) != 0 || argc == 0)
        _exit(2);

    if (is_builtin(argv[0]))
        _exit(run_builtin(argv, argc));

    execvp(argv[0], argv);
    perror(argv[0]);
    _exit(127);
}

int execute_pipeline(char *input, int background)
{
    char *parts[MAX_ARGS];
    int count = split_pipeline(input, parts);
    int pipes[MAX_ARGS][2];
    pid_t pgid = 0;
    pid_t first_pid = -1;
    int status = 0;

    if (count <= 0)
        return 2;

    for (int i = 0; i < count - 1; i++)
        if (pipe(pipes[i]) == -1)
        {
            perror("pipe");
            return 1;
        }

    for (int i = 0; i < count; i++)
    {
        pid_t c = fork();

        if (c == -1)
        {
            perror("fork");
            return 1;
        }

        if (c == 0)
        {
            signal(SIGINT, SIG_DFL);
            signal(SIGTSTP, SIG_DFL);
            signal(SIGQUIT, SIG_DFL);
            signal(SIGCHLD, SIG_DFL);

            if (pgid == 0)
                setpgid(0, 0);
            else
                setpgid(0, pgid);

            if (i > 0)
                dup2(pipes[i - 1][0], STDIN_FILENO);
            if (i < count - 1)
                dup2(pipes[i][1], STDOUT_FILENO);

            for (int j = 0; j < count - 1; j++)
            {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }

            child_exec(parts[i]);
        }

        if (first_pid == -1)
            first_pid = c;
        if (pgid == 0)
            pgid = c;
        setpgid(c, pgid);
    }

    for (int i = 0; i < count - 1; i++)
    {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }

    if (background)
    {
        add_job(pgid, first_pid, input, 0);
        printf("[%d] %d\n", find_job(pgid) + 1, (int)pgid);
        return 0;
    }

    pid = first_pid;

    if (tcsetpgrp(STDIN_FILENO, pgid) == -1 && errno != ENOTTY)
        perror("tcsetpgrp");

    for (int i = 0; i < count; i++)
    {
        int s;
        pid_t r;
        do
        {
            r = waitpid(-pgid, &s, WUNTRACED);
        } while (r == -1 && errno == EINTR);

        if (r > 0)
        {
            status = s;
            if (WIFSTOPPED(s))
            {
                add_job(pgid, first_pid, input, 1);
                printf("\n[%d]+ Stopped %s\n",
                       find_job(pgid) + 1, input);
                break;
            }
        }
    }

    if (WIFEXITED(status))
        last_status = WEXITSTATUS(status);
    else if (WIFSIGNALED(status))
        last_status = 128 + WTERMSIG(status);
    else if (WIFSTOPPED(status))
        last_status = 128 + WSTOPSIG(status);

    if (tcsetpgrp(STDIN_FILENO, getpgrp()) == -1 && errno != ENOTTY)
        perror("tcsetpgrp");

    pid = -1;
    return last_status;
}

int execute_line(char *input, int background)
{
    char command_copy[INPUT_SIZE];
    char *argv[MAX_ARGS];
    int argc = 0;

    strncpy(command_copy, input, sizeof(command_copy) - 1);
    command_copy[sizeof(command_copy) - 1] = '\0';

    if (parse_command(command_copy, argv, &argc) != 0 || argc == 0)
        return 2;

    if (is_builtin(argv[0]))
    {
        /* A builtin with a pipe is handled by execute_pipeline(). */
        return run_builtin(argv, argc);
    }

    if (check_command_type(argv[0]) != EXTERNAL)
    {
        fprintf(stderr, "%s: command not found\n", argv[0]);
        return 127;
    }

    pid = fork();

    if (pid == -1)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        signal(SIGINT, SIG_DFL);
        signal(SIGTSTP, SIG_DFL);
        signal(SIGQUIT, SIG_DFL);
        signal(SIGCHLD, SIG_DFL);

        setpgid(0, 0);

        execvp(argv[0], argv);
        perror(argv[0]);
        _exit(127);
    }

    pid_t child = pid;
    setpgid(child, child);

    if (background)
    {
        add_job(child, child, input, 0);
        printf("[%d] %d\n", find_job(child) + 1, (int)child);
        pid = -1;
        return 0;
    }

    if (tcsetpgrp(STDIN_FILENO, child) == -1 && errno != ENOTTY)
        perror("tcsetpgrp");

    int status;
    pid_t r;
    do
    {
        r = waitpid(child, &status, WUNTRACED);
    } while (r == -1 && errno == EINTR);

    if (r == -1)
    {
        perror("waitpid");
        last_status = 1;
    }
    else if (WIFEXITED(status))
        last_status = WEXITSTATUS(status);
    else if (WIFSIGNALED(status))
        last_status = 128 + WTERMSIG(status);
    else if (WIFSTOPPED(status))
    {
        add_job(child, child, input, 1);
        printf("\n[%d]+ Stopped %s\n", find_job(child) + 1, input);
        last_status = 128 + WSTOPSIG(status);
    }

    if (tcsetpgrp(STDIN_FILENO, getpgrp()) == -1 && errno != ENOTTY)
        perror("tcsetpgrp");

    pid = -1;
    return last_status;
}
