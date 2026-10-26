/*###############################################################################################
 *
 *           Author         : Jeehan Sanglikar
 *           Date           : 21-08-2026
 *           File           : server.c
 *           Description    : Server side of TFTP protocol
 *           Objective      : Send/receive files using TFTP over UDP
 *
###############################################################################################*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <arpa/inet.h>

#include "file.h"
#include "udp.h"
#include "tftp.h"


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


/* Send TFTP ERROR packet */
static int send_error(int sockfd,
                      struct sockaddr_in *client,
                      ecode_t code,
                      const char *message)
{
    char buffer[PACKETSIZE];
    int length;

    length = packet_form_error(buffer, code, message);

    if (length < 0)
    {
        return -1;
    }

    return udp_send_packet(sockfd,
                           buffer,
                           length,
                           client);
}


/*
 * WRQ:
 *
 * Client -> Server : WRQ
 * Server -> Client : ACK 0
 * Client -> Server : DATA 1
 * Server -> Client : ACK 1
 * ...
 */
static int handle_wrq(int sockfd,
                      struct sockaddr_in *client,
                      const char *filename)
{
    FILE *fp;

    char buffer[PACKETSIZE];

    packet_t packet;

    struct sockaddr_in from;

    bnum_t expected_block = 1;

    int length;
    int received;
    int retries;


    printf("Opening file for WRITE: %s\n", filename);
    fflush(stdout);


    if (file_open_write(filename, &fp) < 0)
    {
        perror("file_open_write");

        send_error(sockfd,
                   client,
                   ECODE_2,
                   ESTRING_2);

        return -1;
    }


    /* Send ACK 0 */
    length = packet_form_ack(buffer, 0);

    if (length < 0)
    {
        file_close(fp);
        return -1;
    }


    printf("Sending ACK 0\n");
    fflush(stdout);


    if (udp_send_packet(sockfd,
                        buffer,
                        length,
                        client) < 0)
    {
        perror("udp_send_packet ACK 0");

        file_close(fp);

        return -1;
    }


    printf("ACK 0 sent\n");
    fflush(stdout);


    while (1)
    {
        int got_data = 0;


        for (retries = 0;
             retries < TIMEOUT_LIMIT;
             retries++)
        {
            set_timeout(sockfd);


            printf("Waiting for DATA block %u...\n",
                   expected_block);

            fflush(stdout);


            received = udp_receive_packet(sockfd,
                                           buffer,
                                           PACKETSIZE,
                                           &from);


            if (received < 0)
            {
                printf("Timeout waiting for DATA %u\n",
                       expected_block);

                fflush(stdout);

                /*
                 * Resend previous ACK.
                 */
                length =
                    packet_form_ack(buffer,
                                    (bnum_t)(expected_block - 1));

                if (length > 0)
                {
                    udp_send_packet(sockfd,
                                    buffer,
                                    length,
                                    client);
                }

                continue;
            }


            printf("Received UDP packet of %d bytes\n",
                   received);

            fflush(stdout);


            if (packet_receive_data(buffer,
                                    received,
                                    &packet) == 0)
            {
                printf("DATA block = %u, length = %d\n",
                       packet.blocknum,
                       packet.data_length);

                fflush(stdout);


                if (packet.blocknum == expected_block)
                {
                    got_data = 1;
                    break;
                }
            }
            else
            {
                printf("Invalid DATA packet\n");
                fflush(stdout);
            }
        }


        if (!got_data)
        {
            fprintf(stderr,
                    "Failed waiting for DATA %u\n",
                    expected_block);

            file_close(fp);

            return -1;
        }


        /* Write data */
        if (file_write_block(fp,
                             packet.data,
                             packet.data_length) < 0)
        {
            perror("file_write_block");

            file_close(fp);

            send_error(sockfd,
                       client,
                       ECODE_3,
                       ESTRING_3);

            return -1;
        }


        /* Send ACK */
        length =
            packet_form_ack(buffer,
                            expected_block);


        if (length < 0)
        {
            file_close(fp);
            return -1;
        }


        printf("Sending ACK %u\n",
               expected_block);

        fflush(stdout);


        if (udp_send_packet(sockfd,
                            buffer,
                            length,
                            client) < 0)
        {
            perror("udp_send_packet ACK");

            file_close(fp);

            return -1;
        }


        printf("ACK %u sent\n",
               expected_block);

        fflush(stdout);


        /*
         * Less than 512 bytes means final packet.
         */
        if (packet.data_length < BLIMIT)
        {
            printf("Final DATA packet received\n");
            fflush(stdout);

            break;
        }


        expected_block++;
    }


    file_close(fp);

    printf("WRQ completed successfully: %s\n",
           filename);

    fflush(stdout);

    return 0;
}


/*
 * RRQ:
 *
 * Client -> Server : RRQ
 * Server -> Client : DATA 1
 * Client -> Server : ACK 1
 * ...
 */
static int handle_rrq(int sockfd,
                      struct sockaddr_in *client,
                      const char *filename)
{
    FILE *fp;

    char buffer[PACKETSIZE];
    char data[BLIMIT];

    packet_t packet;

    struct sockaddr_in from;

    bnum_t block = 1;

    int data_length;
    int length;
    int received;
    int retries;


    printf("Opening file for READ: %s\n",
           filename);

    fflush(stdout);


    if (file_open_read(filename, &fp) < 0)
    {
        send_error(sockfd,
                   client,
                   ECODE_1,
                   ESTRING_1);

        return -1;
    }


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


        length =
            packet_form_data(buffer,
                             block,
                             data,
                             data_length);


        if (length < 0)
        {
            file_close(fp);
            return -1;
        }


        for (retries = 0;
             retries < TIMEOUT_LIMIT;
             retries++)
        {
            printf("Sending DATA %u\n",
                   block);

            fflush(stdout);


            if (udp_send_packet(sockfd,
                                buffer,
                                length,
                                client) < 0)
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

                fflush(stdout);

                continue;
            }


            if (packet_receive_ack(buffer,
                                   received,
                                   &packet) == 0)
            {
                if (packet.blocknum == block)
                {
                    printf("ACK %u received\n",
                           block);

                    fflush(stdout);

                    break;
                }
            }
        }


        if (retries == TIMEOUT_LIMIT)
        {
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

    printf("RRQ completed successfully: %s\n",
           filename);

    fflush(stdout);

    return 0;
}


int main(int argc, char *argv[])
{
    int port;
    int sockfd;

    char buffer[PACKETSIZE];

    struct sockaddr_in client_addr;

    socklen_t client_length;

    int received;


    if (argc != 2)
    {
        fprintf(stderr,
                "Usage: %s <port number>\n",
                argv[0]);

        return EXIT_FAILURE;
    }


    port = atoi(argv[1]);

    if (port <= 0 || port > 65535)
    {
        fprintf(stderr,
                "Invalid port: %d\n",
                port);

        return EXIT_FAILURE;
    }


    sockfd = udp_bind_server(port);

    if (sockfd < 0)
    {
        perror("udp_bind_server");
        return EXIT_FAILURE;
    }


    printf("TFTP server listening on port %d\n",
           port);

    printf("Waiting for TFTP request...\n");

    fflush(stdout);


    while (1)
    {
        memset(&client_addr, 0, sizeof(client_addr));

        client_length = sizeof(client_addr);


        printf("\nWaiting for UDP packet on port %d...\n",
               port);

        fflush(stdout);


        received =
            recvfrom(sockfd,
                     buffer,
                     sizeof(buffer),
                     0,
                     (struct sockaddr *)&client_addr,
                     &client_length);


        if (received < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }

            perror("recvfrom");
            continue;
        }


        printf("\n========================================\n");
        printf("TFTP REQUEST RECEIVED!\n");
        printf("Received %d bytes\n",
               received);

        printf("Client IP   : %s\n",
               inet_ntoa(client_addr.sin_addr));

        printf("Client port : %u\n",
               (unsigned int)ntohs(client_addr.sin_port));

        fflush(stdout);


        if (received < 2)
        {
            printf("Packet too small\n");
            fflush(stdout);
            continue;
        }


        /*
         * Display raw opcode.
         */
        {
            unsigned short raw_opcode;

            memcpy(&raw_opcode,
                   buffer,
                   sizeof(raw_opcode));

            printf("Opcode = %u\n",
                   (unsigned int)ntohs(raw_opcode));

            fflush(stdout);
        }


        /*
         * Parse TFTP request.
         */
        {
            packet_t request;

            memset(&request, 0, sizeof(request));


            if (packet_parse(buffer,
                             received,
                             &request) < 0)
            {
                printf("packet_parse() FAILED\n");
                fflush(stdout);

                continue;
            }


            printf("Parsed opcode = %u\n",
                   request.opcode);

            printf("Filename      = %s\n",
                   request.filename);

            printf("Mode          = %s\n",
                   request.mode);

            fflush(stdout);


            /*
             * Create a new transfer socket.
             *
             * IMPORTANT:
             * Port 0 means Linux chooses an
             * available UDP port.
             */
            int transfer_socket =
                udp_rebind_server(0);


            if (transfer_socket < 0)
            {
                perror("udp_rebind_server");
                continue;
            }


            printf("Transfer socket created successfully\n");
            fflush(stdout);


            /*
             * WRQ = upload.
             */
            if (request.opcode == OPCODE_WRQ)
            {
                printf("Handling WRQ...\n");
                fflush(stdout);


                handle_wrq(transfer_socket,
                           &client_addr,
                           request.filename);
            }


            /*
             * RRQ = download.
             */
            else if (request.opcode == OPCODE_RRQ)
            {
                printf("Handling RRQ...\n");
                fflush(stdout);


                handle_rrq(transfer_socket,
                           &client_addr,
                           request.filename);
            }


            else
            {
                printf("Invalid TFTP request opcode\n");
                fflush(stdout);


                send_error(transfer_socket,
                           &client_addr,
                           ECODE_4,
                           ESTRING_4);
            }


            close(transfer_socket);

            printf("Transfer socket closed\n");

            fflush(stdout);
        }
    }


    close(sockfd);

    return EXIT_SUCCESS;
}