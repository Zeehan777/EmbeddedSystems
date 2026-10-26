#include "main.h"

int find_job(pid_t id)
{
    for (int i = 0; i < MAX_JOBS; i++)
        if (jobs[i].active && (jobs[i].pgid == id || jobs[i].pid == id))
            return i;
    return -1;
}

void add_job(pid_t pgid, pid_t child_pid, const char *command, int stopped)
{
    for (int i = 0; i < MAX_JOBS; i++)
    {
        if (!jobs[i].active)
        {
            jobs[i].active = 1;
            jobs[i].pgid = pgid;
            jobs[i].pid = child_pid;
            jobs[i].stopped = stopped;
            strncpy(jobs[i].command, command, INPUT_SIZE - 1);
            jobs[i].command[INPUT_SIZE - 1] = '\0';
            return;
        }
    }
    fprintf(stderr, "msh: job table full\n");
}

void remove_job(int index)
{
    if (index >= 0 && index < MAX_JOBS)
        memset(&jobs[index], 0, sizeof(jobs[index]));
}

void update_jobs(void)
{
    int status;
    pid_t r;

    for (int i = 0; i < MAX_JOBS; i++)
    {
        if (!jobs[i].active)
            continue;

        do
        {
            r = waitpid(-jobs[i].pgid, &status, WNOHANG | WUNTRACED | WCONTINUED);
        } while (r == -1 && errno == EINTR);

        if (r == 0)
            continue;

        if (r == -1)
        {
            if (errno == ECHILD)
                remove_job(i);
            continue;
        }

        if (WIFSTOPPED(status))
        {
            jobs[i].stopped = 1;
        }
        else if (WIFCONTINUED(status))
        {
            jobs[i].stopped = 0;
        }
        else if (WIFEXITED(status) || WIFSIGNALED(status))
        {
            /* For a single-process job this is enough. For a pipeline,
               the group disappears only after all children exit. */
            int alive = kill(-jobs[i].pgid, 0) == 0;
            if (!alive || errno == ESRCH)
            {
                if (WIFEXITED(status))
                    printf("\n[%d] Done (%d) %s\n",
                           i + 1, WEXITSTATUS(status), jobs[i].command);
                else
                    printf("\n[%d] Terminated by signal %d %s\n",
                           i + 1, WTERMSIG(status), jobs[i].command);
                remove_job(i);
            }
        }
    }
}

void print_jobs(void)
{
    update_jobs();

    for (int i = 0; i < MAX_JOBS; i++)
    {
        if (jobs[i].active)
            printf("[%d] %s %s\n",
                   i + 1,
                   jobs[i].stopped ? "Stopped" : "Running",
                   jobs[i].command);
    }
}

static int select_job(char **argv, int argc)
{
    if (argc < 2)
    {
        for (int i = MAX_JOBS - 1; i >= 0; i--)
            if (jobs[i].active)
                return i;
        return -1;
    }

    char *end;
    long n;

    /* Accept shell job number (%1). */
    if (argv[1][0] == '%')
    {
        n = strtol(argv[1] + 1, &end, 10);
        if (*end != '\0' || n <= 0 || n > MAX_JOBS || !jobs[n - 1].active)
            return -1;
        return (int)n - 1;
    }

    /* Or accept a PID. */
    n = strtol(argv[1], &end, 10);
    if (*end != '\0' || n <= 0)
        return -1;

    for (int i = 0; i < MAX_JOBS; i++)
        if (jobs[i].active && (jobs[i].pid == (pid_t)n ||
                               jobs[i].pgid == (pid_t)n))
            return i;

    return -1;
}

int builtin_jobs(char **argv, int argc)
{
    (void)argv;
    (void)argc;
    print_jobs();
    return 0;
}

int builtin_bg(char **argv, int argc)
{
    int idx = select_job(argv, argc);

    if (idx < 0)
    {
        fprintf(stderr, "bg: no such job\n");
        return 1;
    }

    if (kill(-jobs[idx].pgid, SIGCONT) == -1)
    {
        perror("bg");
        return 1;
    }

    jobs[idx].stopped = 0;
    printf("[%d] %s &\n", idx + 1, jobs[idx].command);
    return 0;
}

int builtin_fg(char **argv, int argc)
{
    int idx = select_job(argv, argc);
    int status;
    pid_t r;

    if (idx < 0)
    {
        fprintf(stderr, "fg: no such job\n");
        return 1;
    }

    pid = jobs[idx].pid;

    if (tcsetpgrp(STDIN_FILENO, jobs[idx].pgid) == -1 && errno != ENOTTY)
        perror("tcsetpgrp");

    if (kill(-jobs[idx].pgid, SIGCONT) == -1 && errno != ESRCH)
        perror("fg");

    jobs[idx].stopped = 0;

    do
    {
        r = waitpid(-jobs[idx].pgid, &status, WUNTRACED);
    } while (r == -1 && errno == EINTR);

    if (WIFSTOPPED(status))
    {
        jobs[idx].stopped = 1;
        printf("\n[%d]+ Stopped %s\n", idx + 1, jobs[idx].command);
        last_status = 128 + WSTOPSIG(status);
    }
    else if (WIFEXITED(status))
    {
        last_status = WEXITSTATUS(status);
        remove_job(idx);
    }
    else if (WIFSIGNALED(status))
    {
        last_status = 128 + WTERMSIG(status);
        remove_job(idx);
    }

    if (tcsetpgrp(STDIN_FILENO, getpgrp()) == -1 && errno != ENOTTY)
        perror("tcsetpgrp");

    pid = -1;
    return last_status;
}
