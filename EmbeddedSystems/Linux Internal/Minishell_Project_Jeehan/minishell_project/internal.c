#include "main.h"

void execute_internal_command(char *input_string)
{
    char *argv[MAX_ARGS];
    int argc = 0;

    if (parse_command(input_string, argv, &argc) != 0)
        return;

    if (argc == 0)
        return;

    last_status = run_builtin(argv, argc);
}
