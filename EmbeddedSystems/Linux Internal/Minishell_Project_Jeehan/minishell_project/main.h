#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>
#include <termios.h>

#define BUILDIN    1
#define EXTERNAL   2
#define NO_COMMAND 3

#define INPUT_SIZE 1024
#define MAX_ARGS 128
#define MAX_EXTERNAL_COMMANDS 155
#define MAX_JOBS 128

#define ANSI_COLOUR_RED     "\x1b[31m"
#define ANSI_COLOUR_GREEN   "\x1b[32m"
#define ANSI_COLOUR_YELLOW  "\x1b[33m"
#define ANSI_COLOUR_BLUE    "\x1b[34m"
#define ANSI_COLOUR_MAGENTA "\x1b[35m"
#define ANSI_COLOUR_CYAN    "\x1b[36m"
#define ANSI_COLOUR_RESET   "\x1b[0m"

typedef struct
{
    pid_t pgid;
    pid_t pid;
    int active;
    int stopped;
    char command[INPUT_SIZE];
} Job;

extern pid_t pid;
extern int last_status;
extern char shell_path[PATH_MAX];
extern Job jobs[MAX_JOBS];

void scan_input(char *prompt, char *input_string);
char *get_command(char *input_string);
void copy_change(char *prompt, char *input_string);
int check_command_type(char *command);
void echo(char *input_string, int status);
void execute_internal_command(char *input_string);
void signal_handler(int sig_num);
void extract_external_commands(char **external_commands);

/* Project helpers */
void install_signal_handlers(void);
int execute_line(char *input, int background);
int execute_pipeline(char *input, int background);
int parse_command(char *text, char **argv, int *argc);
int is_builtin(const char *command);
int run_builtin(char **argv, int argc);
int find_job(pid_t id);
void add_job(pid_t pgid, pid_t pid, const char *command, int stopped);
void remove_job(int index);
void update_jobs(void);
void print_jobs(void);
int builtin_jobs(char **argv, int argc);
int builtin_fg(char **argv, int argc);
int builtin_bg(char **argv, int argc);

#endif
