#ifndef TFTP_UDP
#define TFTP_UDP

#include <sys/socket.h>
#include <netinet/in.h>

/*
 * Create and bind server UDP socket.
 *
 * port == 0 means the OS selects
 * an available port.
 */
int udp_bind_server(int port);


/*
 * Create a new UDP socket for
 * an individual TFTP transfer.
 */
int udp_rebind_server(int port);


/*
 * Create client UDP socket and
 * prepare server address.
 */
int udp_bind_client(const char *ip,
                    int port,
                    struct sockaddr_in *server_addr);


/*
 * Send a UDP packet.
 */
int udp_send_packet(int sockfd,
                    const char *buffer,
                    int length,
                    const struct sockaddr_in *destination);


/*
 * Receive a UDP packet.
 */
int udp_receive_packet(int sockfd,
                       char *buffer,
                       int length,
                       struct sockaddr_in *source);

#endif