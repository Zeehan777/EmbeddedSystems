#define _POSIX_C_SOURCE 200809L
#include "common.h"
#include "process_info.h"
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

struct client_info { int fd; struct sockaddr_in addr; };

static void *client_thread(void *arg)
{
    struct client_info *ci = arg;
    int fd = ci->fd;
    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ci->addr.sin_addr, ip, sizeof ip);
    unsigned short port = ntohs(ci->addr.sin_port);
    free(ci);
    char request[RM_MAX_LINE], reply[RM_MAX_REPLY + 1];
    for (;;) {
        int rc = recv_line(fd, request, sizeof request);
        if (rc <= 0) break;
        printf("Incoming Remote Request from %s:%u: %s\n", ip, port, request);
        fflush(stdout);
        process_command(request, reply, RM_MAX_REPLY);
        if (send_reply(fd, reply) != 0) break;
        if (strcmp(request, "exit") == 0) break;
    }
    close(fd);
    printf("Client disconnected: %s:%u\n", ip, port);
    return NULL;
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        return EXIT_FAILURE;
    }
    char *end = NULL;
    long port = strtol(argv[1], &end, 10);
    if (!end || *end || port < 1 || port > 65535) {
        fprintf(stderr, "Invalid port. Use a number from 1 to 65535.\n");
        return EXIT_FAILURE;
    }
    signal(SIGPIPE, SIG_IGN);
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) { perror("socket"); return EXIT_FAILURE; }
    int yes = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons((unsigned short)port);
    if (bind(s, (struct sockaddr *)&addr, sizeof addr) < 0 || listen(s, 16) < 0) {
        perror("bind/listen");
        close(s);
        return EXIT_FAILURE;
    }
    printf("Remote Diagnostics Server listening on port %ld\n", port);
    printf("Keep this process running; press Ctrl+C to stop.\n");
    for (;;) {
        struct sockaddr_in peer;
        socklen_t len = sizeof peer;
        int fd = accept(s, (struct sockaddr *)&peer, &len);
        if (fd < 0) {
            if (errno == EINTR) continue;
            perror("accept");
            continue;
        }
        struct client_info *ci = malloc(sizeof *ci);
        if (!ci) { close(fd); continue; }
        ci->fd = fd;
        ci->addr = peer;
        pthread_t tid;
        if (pthread_create(&tid, NULL, client_thread, ci) != 0) {
            perror("pthread_create");
            close(fd);
            free(ci);
            continue;
        }
        pthread_detach(tid);
    }
    close(s);
    return EXIT_SUCCESS;
}
