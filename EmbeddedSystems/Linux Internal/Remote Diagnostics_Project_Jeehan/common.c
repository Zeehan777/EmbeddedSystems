#include "common.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int send_all(int fd, const void *buf, size_t len)
{
    const char *p = buf;
    size_t sent = 0;
    while (sent < len) {
        ssize_t n = send(fd, p + sent, len - sent, 0);
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (n == 0) return -1;
        sent += (size_t)n;
    }
    return 0;
}

/* Requests are newline terminated. */
int recv_line(int fd, char *buf, size_t cap)
{
    size_t used = 0;
    if (cap < 2) return -1;
    while (used + 1 < cap) {
        char c;
        ssize_t n = recv(fd, &c, 1, 0);
        if (n == 0) {
            if (used == 0) return 0;
            break;
        }
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (c == '\n') break;
        if (c != '\r') buf[used++] = c;
    }
    buf[used] = '\0';
    return 1;
}

/* Replies use a 32-bit length prefix, so multiline output is safe. */
int send_reply(int fd, const char *text)
{
    size_t len = strlen(text);
    if (len > RM_MAX_REPLY) return -1;
    unsigned int n = (unsigned int)len;
    unsigned char hdr[4] = {
        (unsigned char)((n >> 24) & 255),
        (unsigned char)((n >> 16) & 255),
        (unsigned char)((n >> 8) & 255),
        (unsigned char)(n & 255)
    };
    return send_all(fd, hdr, sizeof hdr) || send_all(fd, text, len) ? -1 : 0;
}

int recv_reply(int fd, char *buf, size_t cap)
{
    unsigned char hdr[4];
    size_t got = 0;
    while (got < sizeof hdr) {
        ssize_t n = recv(fd, hdr + got, sizeof hdr - got, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return -1;
        got += (size_t)n;
    }
    unsigned int len = ((unsigned int)hdr[0] << 24) |
                       ((unsigned int)hdr[1] << 16) |
                       ((unsigned int)hdr[2] << 8) |
                       (unsigned int)hdr[3];
    if ((size_t)len >= cap || len > RM_MAX_REPLY) return -1;
    got = 0;
    while (got < len) {
        ssize_t n = recv(fd, buf + got, len - got, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return -1;
        got += (size_t)n;
    }
    buf[len] = '\0';
    return 0;
}
