#ifndef COMMON_H
#define COMMON_H

#define _POSIX_C_SOURCE 200809L
#include <stddef.h>

#define RM_MAX_LINE 1024
#define RM_MAX_REPLY 16384
#define RM_DEFAULT_PORT 5050

int send_all(int fd, const void *buf, size_t len);
int recv_line(int fd, char *buf, size_t cap);
int send_reply(int fd, const char *text);
int recv_reply(int fd, char *buf, size_t cap);

#endif
