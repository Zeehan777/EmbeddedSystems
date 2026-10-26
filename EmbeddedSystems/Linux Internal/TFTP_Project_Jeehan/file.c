#include <stdio.h>
#include <errno.h>
#include "file.h"
int file_open_read(const char*n,FILE**f){if(!n||!f){errno=EINVAL;return -1;}*f=fopen(n,"rb");return *f?0:-1;}
int file_open_write(const char*n,FILE**f){if(!n||!f){errno=EINVAL;return -1;}*f=fopen(n,"wb");return *f?0:-1;}
int file_read_block(FILE*f,char*b,int n){size_t r;if(!f||!b||n<=0){errno=EINVAL;return -1;}r=fread(b,1,(size_t)n,f);return ferror(f)?-1:(int)r;}
int file_write_block(FILE*f,const char*b,int n){return f&&b&&n>=0&&fwrite(b,1,(size_t)n,f)==(size_t)n?0:-1;}
void file_close(FILE*f){if(f)fclose(f);}
