#ifndef TFTP_FILE_H
#define TFTP_FILE_H
#include <stdio.h>
int file_open_read(const char*,FILE**);
int file_open_write(const char*,FILE**);
int file_read_block(FILE*,char*,int);
int file_write_block(FILE*,const char*,int);
void file_close(FILE*);
#endif
