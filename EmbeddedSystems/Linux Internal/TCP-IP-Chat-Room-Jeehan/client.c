#include "client.h"

int sockfd;

void to_upper(char *str)
{
    int i;

    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
            str[i] = str[i] - 32;
    }
}

void printing_online_users(int fd, char *name)
{
    packet pkt;

    memset(&pkt, 0, sizeof(pkt));

    strcpy(pkt.sender, name);
    pkt.type = ONLINE_LIST;

    if (send(fd, &pkt, sizeof(pkt), 0) < 0)
        perror("send");
}

void *receive_thread(void *args)
{
    int fd = *(int *)args;
    packet pkt;

    while (1)
    {
        memset(&pkt, 0, sizeof(pkt));

        if (recv(fd, &pkt, sizeof(pkt), 0) <= 0)
        {
            printf("\nServer disconnected.\n");
            exit(EXIT_FAILURE);
        }

        switch (pkt.type)
        {
            case ONLINE_LIST:
                printf("\n%s\n", pkt.message);
                break;

            case SINGLE_CHAT:
                printf("\n%s -> %s : %s\n",
                       pkt.sender,
                       pkt.receiver,
                       pkt.message);
                break;

            case GROUP_CHAT:
                printf("\n%s : %s\n",
                       pkt.sender,
                       pkt.message);
                break;

            case ERROR_MSG:
                printf("\n%s\n", pkt.message);
                break;

            case NO_ONLINE:
                printf("\nNo online users.\n");
                break;

            case SER_CRASH:
                printf("\nServer terminated.\n");
                exit(EXIT_FAILURE);

            default:
                break;
        }

        fflush(stdout);
    }

    return NULL;
}

void exit_handler(int num)
{
    packet pkt;

    (void)num;

    memset(&pkt, 0, sizeof(pkt));

    pkt.type = EXIT;

    send(sockfd, &pkt, sizeof(pkt), 0);

    close(sockfd);

    exit(EXIT_SUCCESS);
}

int main(void)
{
    struct sockaddr_in server_addr;
    pthread_t tid;

    cred user;
    packet pkt;

    char choice[10];
    char input[100];
    char *ptr;

    signal(SIGINT, exit_handler);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ID);

    if (connect(sockfd,
                (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0)
    {
        perror("connect");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf(GREEN "\n====================================\n" RESET);
    printf(GREEN "       TCP/IP CHAT ROOM CLIENT\n" RESET);
    printf(GREEN "====================================\n" RESET);

    if (pthread_create(&tid,
                       NULL,
                       receive_thread,
                       &sockfd) != 0)
    {
        perror("pthread_create");
        close(sockfd);
        return EXIT_FAILURE;
    }

    while (1)
    {
        memset(&user, 0, sizeof(user));

        printf("\n====================================\n");
        printf("1. Login\n");
        printf("2. Register\n");
        printf("3. Exit\n");
        printf("====================================\n");
        printf("Enter choice: ");

        if (fgets(choice, sizeof(choice), stdin) == NULL)
            break;

        choice[strcspn(choice, "\n")] = '\0';

        if (strcmp(choice, "1") == 0)
        {
            user.option = 1;

            printf("Enter username: ");

            if (fgets(user.user_name,
                      sizeof(user.user_name),
                      stdin) == NULL)
                continue;

            user.user_name[strcspn(user.user_name, "\n")] = '\0';

            printf("Enter password: ");

            if (fgets(user.password,
                      sizeof(user.password),
                      stdin) == NULL)
                continue;

            user.password[strcspn(user.password, "\n")] = '\0';

            if (send(sockfd,
                     &user,
                     sizeof(user),
                     0) < 0)
            {
                perror("send");
                break;
            }

            sleep(1);
        }
        else if (strcmp(choice, "2") == 0)
        {
            user.option = 2;

            printf("Enter username: ");

            if (fgets(user.user_name,
                      sizeof(user.user_name),
                      stdin) == NULL)
                continue;

            user.user_name[strcspn(user.user_name, "\n")] = '\0';

            printf("Enter password: ");

            if (fgets(user.password,
                      sizeof(user.password),
                      stdin) == NULL)
                continue;

            user.password[strcspn(user.password, "\n")] = '\0';

            if (send(sockfd,
                     &user,
                     sizeof(user),
                     0) < 0)
            {
                perror("send");
                break;
            }

            sleep(1);
        }
        else if (strcmp(choice, "3") == 0)
        {
            exit_handler(SIGINT);
        }
        else
        {
            printf("Invalid choice.\n");
            continue;
        }

        while (1)
        {
            printf("\nCommands:\n");
            printf("LIST\n");
            printf("PRIVATE <username> <message>\n");
            printf("GROUP <message>\n");
            printf("EXIT\n");
            printf("Command: ");

            if (fgets(input, sizeof(input), stdin) == NULL)
                break;

            input[strcspn(input, "\n")] = '\0';

            if (strcmp(input, "LIST") == 0)
            {
                printing_online_users(sockfd, user.user_name);
            }
            else if (strncmp(input, "PRIVATE ", 8) == 0)
            {
                memset(&pkt, 0, sizeof(pkt));

                pkt.type = SINGLE_CHAT;
                strcpy(pkt.sender, user.user_name);

                ptr = input + 8;

                if (sscanf(ptr,
                           "%29s %[^\n]",
                           pkt.receiver,
                           pkt.message) < 2)
                {
                    printf("Usage: PRIVATE <username> <message>\n");
                    continue;
                }

                if (send(sockfd,
                         &pkt,
                         sizeof(pkt),
                         0) < 0)
                    perror("send");
            }
            else if (strncmp(input, "GROUP ", 6) == 0)
            {
                memset(&pkt, 0, sizeof(pkt));

                pkt.type = GROUP_CHAT;
                strcpy(pkt.sender, user.user_name);
                strcpy(pkt.message, input + 6);

                if (send(sockfd,
                         &pkt,
                         sizeof(pkt),
                         0) < 0)
                    perror("send");
            }
            else if (strcmp(input, "EXIT") == 0)
            {
                exit_handler(SIGINT);
            }
            else
            {
                printf("Unknown command.\n");
            }
        }
    }

    close(sockfd);

    return EXIT_SUCCESS;
}