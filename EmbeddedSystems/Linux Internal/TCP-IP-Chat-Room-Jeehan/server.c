#include "server.h"

details *head = NULL;
online_list *o_head = NULL;

int main(void)
{
    int sockfd;
    int *newfd;

    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;

    socklen_t addr_size = sizeof(client_addr);

    pthread_t tid;

    signal(SIGINT, exit_handle);

    read_data_to_list();

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    int opt = 1;

    if (setsockopt(sockfd,
                   SOL_SOCKET,
                   SO_REUSEADDR,
                   &opt,
                   sizeof(opt)) < 0)
    {
        perror("setsockopt");
        close(sockfd);
        return EXIT_FAILURE;
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ID);
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("bind");
        close(sockfd);
        return EXIT_FAILURE;
    }

    if (listen(sockfd, 10) < 0)
    {
        perror("listen");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf(GREEN "====================================\n" RESET);
    printf(GREEN "       TCP/IP CHAT ROOM SERVER\n" RESET);
    printf(GREEN "====================================\n" RESET);
    printf("Server started on %s:%d\n", SERVER_ID, PORT);
    printf("Waiting for clients...\n");

    while (1)
    {
        newfd = malloc(sizeof(int));

        if (newfd == NULL)
        {
            perror("malloc");
            continue;
        }

        *newfd = accept(sockfd,
                        (struct sockaddr *)&client_addr,
                        &addr_size);

        if (*newfd < 0)
        {
            perror("accept");
            free(newfd);
            continue;
        }

        printf("New client connected: %s\n",
               inet_ntoa(client_addr.sin_addr));

        if (pthread_create(&tid,
                           NULL,
                           client_fun,
                           newfd) != 0)
        {
            perror("pthread_create");
            close(*newfd);
            free(newfd);
            continue;
        }

        pthread_detach(tid);
    }

    close(sockfd);

    return EXIT_SUCCESS;
}