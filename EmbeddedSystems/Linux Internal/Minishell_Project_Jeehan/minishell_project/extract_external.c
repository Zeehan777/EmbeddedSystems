#include "main.h"

void extract_external_commands(char **external_commands)
{
    char buffer[INPUT_SIZE];
    int j = 0;
    int fd = open("external_commands.txt", O_RDONLY);

    if (fd == -1)
    {
        perror("external_commands.txt");
        external_commands[0] = NULL;
        return;
    }

    size_t len = 0;
    char ch;
    while (read(fd, &ch, 1) > 0)
    {
        if (ch == '\n' || ch == '\r')
        {
            if (len == 0)
                continue;

            buffer[len] = '\0';
            if (j < MAX_EXTERNAL_COMMANDS - 1)
            {
                external_commands[j] = strdup(buffer);
                if (!external_commands[j])
                {
                    perror("strdup");
                    break;
                }
                j++;
            }
            len = 0;
        }
        else if (len < sizeof(buffer) - 1)
        {
            buffer[len++] = ch;
        }
    }

    if (len > 0 && j < MAX_EXTERNAL_COMMANDS - 1)
    {
        buffer[len] = '\0';
        external_commands[j++] = strdup(buffer);
    }

    external_commands[j] = NULL;
    close(fd);
}
