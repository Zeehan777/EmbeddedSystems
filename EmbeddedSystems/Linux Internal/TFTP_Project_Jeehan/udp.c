/*###############################################################################################
 *
 *           Author         : Jeehan Sanglikar
 *           Date           : 21-08-2026
 *           File           : udp.c
 *           Description    : UDP socket functions for TFTP
 *           Objective      : Create, bind, send and receive UDP packets
 *
###############################################################################################*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "udp.h"


/*
 * Function : udp_bind_server
 * Description :
 *     Creates a UDP socket and binds it to the given port.
 *
 *     Port 0 is allowed. In that case Linux automatically
 *     selects an available UDP port.
 */
int udp_bind_server(int port)
{
    int sockfd;
    int opt = 1;

    struct sockaddr_in server_addr;

    if (port < 0 || port > 65535)
    {
        errno = EINVAL;
        return -1;
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        perror("socket");
        return -1;
    }

    if (setsockopt(sockfd,
                   SOL_SOCKET,
                   SO_REUSEADDR,
                   &opt,
                   sizeof(opt)) < 0)
    {
        perror("setsockopt");
        close(sockfd);
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons((unsigned short)port);

    if (bind(sockfd,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("bind");
        close(sockfd);
        return -1;
    }

    /*
     * Print actual port.
     * Useful when port 0 is used.
     */
    if (port == 0)
    {
        socklen_t len = sizeof(server_addr);

        if (getsockname(sockfd,
                        (struct sockaddr *)&server_addr,
                        &len) == 0)
        {
            printf("UDP transfer socket bound to port %u\n",
                   (unsigned int)ntohs(server_addr.sin_port));
        }
    }

    return sockfd;
}


/*
 * Function : udp_rebind_server
 * Description :
 *     Create a separate UDP socket for one TFTP transfer.
 *
 *     IMPORTANT:
 *     Passing port 0 causes Linux to select an ephemeral port.
 */
int udp_rebind_server(int port)
{
    return udp_bind_server(port);
}


/*
 * Function : udp_bind_client
 * Description :
 *     Creates the client UDP socket and fills server address.
 *
 *     The client socket is NOT bound to a fixed local port.
 *     Linux automatically chooses the local UDP port.
 */
int udp_bind_client(const char *ip,
                    int port,
                    struct sockaddr_in *server_addr)
{
    int sockfd;

    if (ip == NULL ||
        server_addr == NULL ||
        port <= 0 ||
        port > 65535)
    {
        errno = EINVAL;
        return -1;
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        perror("socket");
        return -1;
    }

    memset(server_addr, 0, sizeof(*server_addr));

    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons((unsigned short)port);

    if (inet_pton(AF_INET,
                  ip,
                  &server_addr->sin_addr) != 1)
    {
        fprintf(stderr,
                "Invalid server IP address: %s\n",
                ip);

        close(sockfd);

        errno = EINVAL;

        return -1;
    }

    printf("Client UDP socket created: %d\n",
           sockfd);

    printf("Destination: %s:%d\n",
           ip,
           port);

    return sockfd;
}


/*
 * Function : udp_send_packet
 * Description :
 *     Send a UDP packet.
 */
int udp_send_packet(int sockfd,
                    const char *buffer,
                    int length,
                    const struct sockaddr_in *destination)
{
    ssize_t bytes_sent;

    char ip[INET_ADDRSTRLEN];

    if (sockfd < 0 ||
        buffer == NULL ||
        destination == NULL ||
        length <= 0)
    {
        errno = EINVAL;
        return -1;
    }

    if (inet_ntop(AF_INET,
                  &destination->sin_addr,
                  ip,
                  sizeof(ip)) == NULL)
    {
        strcpy(ip, "unknown");
    }

    printf("[UDP SEND] fd=%d -> %s:%u, %d bytes\n",
           sockfd,
           ip,
           (unsigned int)ntohs(destination->sin_port),
           length);

    bytes_sent =
        sendto(sockfd,
               buffer,
               (size_t)length,
               0,
               (const struct sockaddr *)destination,
               sizeof(*destination));

    if (bytes_sent < 0)
    {
        perror("sendto");
        return -1;
    }

    printf("[UDP SEND] sent %ld bytes successfully\n",
           (long)bytes_sent);

    return (int)bytes_sent;
}


/*
 * Function : udp_receive_packet
 * Description :
 *     Receive one UDP packet and return sender address.
 */
int udp_receive_packet(int sockfd,
                       char *buffer,
                       int length,
                       struct sockaddr_in *sender)
{
    socklen_t sender_length;
    ssize_t received;

    if (sockfd < 0 ||
        buffer == NULL ||
        sender == NULL ||
        length <= 0)
    {
        errno = EINVAL;
        return -1;
    }

    memset(sender, 0, sizeof(*sender));

    sender_length = sizeof(*sender);

    received =
        recvfrom(sockfd,
                 buffer,
                 (size_t)length,
                 0,
                 (struct sockaddr *)sender,
                 &sender_length);

    if (received < 0)
    {
        /*
         * EAGAIN/EWOULDBLOCK means receive timeout.
         * Do not print it as a fatal error.
         */
        if (errno == EAGAIN ||
            errno == EWOULDBLOCK)
        {
            return -1;
        }

        if (errno == EINTR)
        {
            return -1;
        }

        perror("recvfrom");

        return -1;
    }

    printf("[UDP RECEIVE] fd=%d <- %s:%u, %ld bytes\n",
           sockfd,
           inet_ntoa(sender->sin_addr),
           (unsigned int)ntohs(sender->sin_port),
           (long)received);

    return (int)received;
}