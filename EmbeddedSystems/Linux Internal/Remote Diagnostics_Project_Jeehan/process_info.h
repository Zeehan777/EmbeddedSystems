#ifndef PROCESS_INFO_H
#define PROCESS_INFO_H
#include <sys/types.h>
int process_command(const char *request, char *reply, unsigned long reply_cap);
#endif
