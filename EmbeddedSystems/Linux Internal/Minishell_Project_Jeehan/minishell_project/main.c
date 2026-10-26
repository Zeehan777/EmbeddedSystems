/*
 * Minishell - Linux Internals Project
   Name - Jeehan Sanglikar
   Roll No - 25045f_010
 */
#include "main.h"

pid_t pid = -1;
int last_status = 0;
char shell_path[PATH_MAX] = "msh";
Job jobs[MAX_JOBS];

static void set_shell_path(const char *argv0)
{
    char resolved[PATH_MAX];

    if (readlink("/proc/self/exe", resolved, sizeof(resolved) - 1) > 0)
    {
        ssize_t n = readlink("/proc/self/exe", resolved, sizeof(resolved) - 1);
        if (n > 0)
        {
            resolved[n] = '\0';
            strncpy(shell_path, resolved, sizeof(shell_path) - 1);
            shell_path[sizeof(shell_path) - 1] = '\0';
            return;
        }
    }

    if (argv0 && argv0[0])
    {
        strncpy(shell_path, argv0, sizeof(shell_path) - 1);
        shell_path[sizeof(shell_path) - 1] = '\0';
    }
}

int main(int argc, char **argv)
{
    char input_string[INPUT_SIZE];
    char prompt[INPUT_SIZE] = "msh";

    (void)argc;
    set_shell_path(argv[0]);

    install_signal_handlers();

    system("clear >/dev/null 2>&1");

    scan_input(prompt, input_string);
    return last_status;
}
