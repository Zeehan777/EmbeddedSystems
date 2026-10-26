/*###############################################################################################
 *
 *           Author         : Jeehan Sanglikar
 *           Date           : 21-08-2026
 *           File           : client.c
 *           Descriptions   : Client side of TFTP protocol
 *           Objective      : Send/receive files to/from server
 *           Usage          : ./client <server ip> <port> <filename> <output filename> [get|put]
 *
###############################################################################################*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <errno.h>

#include "udp.h"
#include "tftp.h"
#include "file.h"


/*
 * Set socket receive timeout.
 */
static int set_timeout(int sockfd)
{
    struct timeval tv;

    tv.tv_sec = TIMEOUT;
    tv.tv_usec = 0;

    return setsockopt(sockfd,
                      SOL_SOCKET,
                      SO_RCVTIMEO,
                      &tv,
                      sizeof(tv));
}


/*
 * Print packet information.
 */
static void print_packet_info(const char *message,
                              const char *buffer,
                              int length)
{
    unsigned short opcode;

    printf("%s\n", message);
    printf("Packet length: %d\n", length);

    if (length >= 2)
    {
        memcpy(&opcode,
               buffer,
               sizeof(opcode));

        printf("Opcode: %u\n",
               ntohs(opcode));
    }
}


/*
 * GET operation.
 */
static int client_get(int sockfd,
                      struct sockaddr_in *server,
                      const char *remote_filename,
                      const char *local_filename)
{
    FILE *fp;

    char buffer[PACKETSIZE];

    packet_t packet;

    struct sockaddr_in from;

    bnum_t expected_block = 1;

    int packet_length;
    int received;
    int retries;


    if (file_open_write(local_filename,
                        &fp) < 0)
    {
        perror("output file");
        return -1;
    }


    packet_length =
        packet_form_rrq(buffer,
                        remote_filename,
                        MODE_OCTET);


    if (packet_length < 0)
    {
        file_close(fp);
        return -1;
    }


    print_packet_info("Sending RRQ",
                      buffer,
                      packet_length);


    for (retries = 0;
         retries < TIMEOUT_LIMIT;
         retries++)
    {
        printf("Sending RRQ attempt %d\n",
               retries + 1);


        if (udp_send_packet(sockfd,
                            buffer,
                            packet_length,
                            server) < 0)
        {
            file_close(fp);
            return -1;
        }


        set_timeout(sockfd);


        received =
            udp_receive_packet(sockfd,
                               buffer,
                               PACKETSIZE,
                               &from);


        if (received < 0)
        {
            printf("Timeout waiting for DATA 1\n");
            continue;
        }


        printf("Received packet from %s:%u\n",
               inet_ntoa(from.sin_addr),
               ntohs(from.sin_port));


        if (packet_receive_error(buffer,
                                 received,
                                 &packet) == 0)
        {
            fprintf(stderr,
                    "Server error: %s\n",
                    packet.estring);

            file_close(fp);
            return -1;
        }


        if (packet_receive_data(buffer,
                                received,
                                &packet) == 0)
        {
            if (packet.blocknum == 1)
            {
                break;
            }
        }
    }


    if (retries == TIMEOUT_LIMIT)
    {
        fprintf(stderr,
                "Timeout waiting for DATA 1\n");

        file_close(fp);
        return -1;
    }


    /*
     * TFTP server changes to a transfer port.
     */
    *server = from;


    while (1)
    {
        if (packet.blocknum != expected_block)
        {
            file_close(fp);
            return -1;
        }


        if (file_write_block(fp,
                             packet.data,
                             packet.data_length) < 0)
        {
            file_close(fp);
            return -1;
        }


        packet_length =
            packet_form_ack(buffer,
                            expected_block);


        if (packet_length < 0)
        {
            file_close(fp);
            return -1;
        }


        if (udp_send_packet(sockfd,
                            buffer,
                            packet_length,
                            server) < 0)
        {
            file_close(fp);
            return -1;
        }


        if (packet.data_length < BLIMIT)
        {
            break;
        }


        expected_block++;


        for (retries = 0;
             retries < TIMEOUT_LIMIT;
             retries++)
        {
            set_timeout(sockfd);


            received =
                udp_receive_packet(sockfd,
                                   buffer,
                                   PACKETSIZE,
                                   &from);


            if (received < 0)
            {
                packet_length =
                    packet_form_ack(buffer,
                                    (bnum_t)(expected_block - 1));

                if (packet_length > 0)
                {
                    udp_send_packet(sockfd,
                                    buffer,
                                    packet_length,
                                    server);
                }

                continue;
            }


            if (packet_receive_data(buffer,
                                     received,
                                     &packet) == 0)
            {
                if (packet.blocknum == expected_block)
                {
                    break;
                }
            }
        }


        if (retries == TIMEOUT_LIMIT)
        {
            file_close(fp);
            return -1;
        }
    }


    file_close(fp);

    return 0;
}


/*
 * PUT operation.
 */
static int client_put(int sockfd,
                      struct sockaddr_in *server,
                      const char *local_filename,
                      const char *remote_filename)
{
    FILE *fp;

    char buffer[PACKETSIZE];
    char data[BLIMIT];

    packet_t packet;

    struct sockaddr_in from;

    bnum_t block = 1;

    int packet_length;
    int received;
    int retries;
    int data_length;


    /*
     * Open local file.
     */
    if (file_open_read(local_filename,
                       &fp) < 0)
    {
        perror("input file");
        return -1;
    }


    /*
     * Build WRQ.
     */
    packet_length =
        packet_form_wrq(buffer,
                        remote_filename,
                        MODE_OCTET);


    if (packet_length < 0)
    {
        file_close(fp);
        return -1;
    }


    printf("\n========== PUT ==========\n");
    printf("Server: %s:%u\n",
           inet_ntoa(server->sin_addr),
           ntohs(server->sin_port));

    printf("Local file : %s\n",
           local_filename);

    printf("Remote file: %s\n",
           remote_filename);

    print_packet_info("WRQ packet created",
                      buffer,
                      packet_length);


    /*
     * Send WRQ and wait for ACK 0.
     */
    for (retries = 0;
         retries < TIMEOUT_LIMIT;
         retries++)
    {
        printf("\nSending WRQ attempt %d\n",
               retries + 1);


        if (udp_send_packet(sockfd,
                            buffer,
                            packet_length,
                            server) < 0)
        {
            perror("udp_send_packet");

            file_close(fp);
            return -1;
        }


        printf("WRQ sent to %s:%u\n",
               inet_ntoa(server->sin_addr),
               ntohs(server->sin_port));


        if (set_timeout(sockfd) < 0)
        {
            perror("setsockopt");
        }


        received =
            udp_receive_packet(sockfd,
                               buffer,
                               PACKETSIZE,
                               &from);


        if (received < 0)
        {
            printf("No response: %s\n",
                   strerror(errno));

            continue;
        }


        printf("\nReceived response from %s:%u\n",
               inet_ntoa(from.sin_addr),
               ntohs(from.sin_port));


        print_packet_info("Response packet",
                          buffer,
                          received);


        /*
         * Check ERROR first.
         */
        if (packet_receive_error(buffer,
                                 received,
                                 &packet) == 0)
        {
            fprintf(stderr,
                    "Server error %u: %s\n",
                    packet.ecode,
                    packet.estring);

            file_close(fp);
            return -1;
        }


        /*
         * Check ACK.
         */
        if (packet_receive_ack(buffer,
                               received,
                               &packet) == 0)
        {
            printf("ACK block received: %u\n",
                   packet.blocknum);


            if (packet.blocknum == 0)
            {
                /*
                 * IMPORTANT:
                 * The server now uses this UDP
                 * source port for this transfer.
                 */
                *server = from;

                printf("ACK 0 received successfully\n");

                printf("Transfer server is now %s:%u\n",
                       inet_ntoa(server->sin_addr),
                       ntohs(server->sin_port));

                break;
            }
        }


        printf("Unexpected response received\n");
    }


    if (retries == TIMEOUT_LIMIT)
    {
        fprintf(stderr,
                "\nTimeout waiting for ACK 0\n");

        file_close(fp);
        return -1;
    }


    /*
     * Send DATA packets.
     */
    while (1)
    {
        data_length =
            file_read_block(fp,
                            data,
                            BLIMIT);


        if (data_length < 0)
        {
            file_close(fp);
            return -1;
        }


        packet_length =
            packet_form_data(buffer,
                             block,
                             data,
                             data_length);


        if (packet_length < 0)
        {
            file_close(fp);
            return -1;
        }


        for (retries = 0;
             retries < TIMEOUT_LIMIT;
             retries++)
        {
            printf("Sending DATA block %u (%d bytes)\n",
                   block,
                   data_length);


            if (udp_send_packet(sockfd,
                                buffer,
                                packet_length,
                                server) < 0)
            {
                file_close(fp);
                return -1;
            }


            set_timeout(sockfd);


            received =
                udp_receive_packet(sockfd,
                                   buffer,
                                   PACKETSIZE,
                                   &from);


            if (received < 0)
            {
                printf("Timeout waiting for ACK %u\n",
                       block);

                continue;
            }


            if (packet_receive_ack(buffer,
                                   received,
                                   &packet) == 0)
            {
                printf("Received ACK %u\n",
                       packet.blocknum);


                if (packet.blocknum == block)
                {
                    break;
                }
            }
        }


        if (retries == TIMEOUT_LIMIT)
        {
            fprintf(stderr,
                    "Timeout waiting for ACK %u\n",
                    block);

            file_close(fp);
            return -1;
        }


        if (data_length < BLIMIT)
        {
            break;
        }


        block++;
    }


    file_close(fp);

    printf("PUT completed successfully\n");

    return 0;
}


int main(int argc, char *argv[])
{
    int sockfd;
    int port;
    int result;

    struct sockaddr_in server;


    if (argc != 6)
    {
        fprintf(stderr,
                "Usage: %s <server ip> <port> "
                "<filename> <output filename> [get|put]\n",
                argv[0]);

        return EXIT_FAILURE;
    }


    port = atoi(argv[2]);


    if (port <= 0 || port > 65535)
    {
        fprintf(stderr,
                "Invalid port: %d\n",
                port);

        return EXIT_FAILURE;
    }


    sockfd =
        udp_bind_client(argv[1],
                        port,
                        &server);


    if (sockfd < 0)
    {
        return EXIT_FAILURE;
    }


    printf("Client socket created: %d\n",
           sockfd);


    if (strcmp(argv[5], "get") == 0)
    {
        result =
            client_get(sockfd,
                       &server,
                       argv[3],
                       argv[4]);
    }
    else if (strcmp(argv[5], "put") == 0)
    {
        result =
            client_put(sockfd,
                       &server,
                       argv[3],
                       argv[4]);
    }
    else
    {
        fprintf(stderr,
                "Operation must be get or put\n");

        close(sockfd);

        return EXIT_FAILURE;
    }


    close(sockfd);


    if (result < 0)
    {
        fprintf(stderr,
                "TFTP transfer failed\n");

        return EXIT_FAILURE;
    }


    printf("\nTFTP transfer completed successfully\n");

    return EXIT_SUCCESS;
}