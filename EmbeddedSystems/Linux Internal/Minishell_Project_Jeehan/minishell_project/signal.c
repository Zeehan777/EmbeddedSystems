#include "main.h"

void signal_handler(int sig_num)
{
    if (sig_num == SIGINT || sig_num == SIGTSTP)
    {
        /*
         * The shell prompt is handled by scan_input().
         * Do not print a newline here because fgets() interruption
         * is handled there.
         */
    }
}

static void sigchld_handler(int sig)
{
    (void)sig;
}

void install_signal_handlers(void)
{
    struct sigaction sa;

    memset(&sa, 0, sizeof(sa));

    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);

    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTSTP, &sa, NULL);
    sigaction(SIGQUIT, &sa, NULL);

    signal(SIGTTIN, SIG_IGN);
    signal(SIGTTOU, SIG_IGN);

    memset(&sa, 0, sizeof(sa));

    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;

    sigaction(SIGCHLD, &sa, NULL);
}