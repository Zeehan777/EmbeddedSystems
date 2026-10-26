#define _POSIX_C_SOURCE 200809L
#include "common.h"
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <termios.h>
#include <unistd.h>

#define HIST_MAX 50
#define HIST_FILE ".remote_history"

static char history[HIST_MAX][RM_MAX_LINE];
static size_t hist_count;

static void history_add(const char *line)
{
    if (!line || !*line) return;
    if (hist_count && strcmp(history[hist_count - 1], line) == 0) return;
    if (hist_count == HIST_MAX) {
        memmove(history, history + 1, (HIST_MAX - 1) * sizeof history[0]);
        --hist_count;
    }
    snprintf(history[hist_count++], RM_MAX_LINE, "%s", line);
}

static void history_load(void)
{
    FILE *f = fopen(HIST_FILE, "r");
    if (!f) return;
    char line[RM_MAX_LINE];
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = '\0';
        history_add(line);
    }
    fclose(f);
}

static void history_save(void)
{
    FILE *f = fopen(HIST_FILE, "w");
    if (!f) { perror("saving history"); return; }
    for (size_t i = 0; i < hist_count; ++i) fprintf(f, "%s\n", history[i]);
    fclose(f);
}

static void show_help(void)
{
    puts("Available commands:");
    puts("  get-mem <process-name>        - resident memory usage");
    puts("  get-cpu-usage <process-name>  - CPU time since process start");
    puts("  get-ports-used <process-name> - socket ports used by process");
    puts("  get-open-fd <process-name>    - open file descriptors");
    puts("  kill <process-name>           - send SIGTERM to a uniquely matched process");
    puts("  history                       - show stored command history");
    puts("  help                          - show this help");
    puts("  exit                          - disconnect from server");
    puts("Use Up/Down arrows to navigate command history in an interactive terminal.");
}

static void show_history(void)
{
    if (!hist_count) { puts("No command history."); return; }
    for (size_t i = 0; i < hist_count; ++i)
        printf("%2zu  %s\n", i + 1, history[i]);
}

/* Basic terminal line editor with Up/Down history support. */
static int read_command(char *buf, size_t cap)
{
    struct termios oldt, raw;
    if (!isatty(STDIN_FILENO) || tcgetattr(STDIN_FILENO, &oldt) != 0) {
        if (!fgets(buf, (int)cap, stdin)) return 0;
        buf[strcspn(buf, "\r\n")] = '\0';
        return 1;
    }
    raw = oldt;
    raw.c_lflag &= (tcflag_t) ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) != 0) {
        if (!fgets(buf, (int)cap, stdin)) return 0;
        buf[strcspn(buf, "\r\n")] = '\0';
        return 1;
    }
    size_t len = 0;
    long pos = (long)hist_count;
    buf[0] = '\0';
    for (;;) {
        unsigned char c;
        ssize_t n = read(STDIN_FILENO, &c, 1);
        if (n <= 0) { tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt); return 0; }
        if (c == '\n' || c == '\r') {
            putchar('\n');
            break;
        }
        if (c == 4 && len == 0) { tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt); return 0; }
        if (c == 127 || c == 8) {
            if (len) { --len; buf[len] = '\0'; fputs("\b \b", stdout); fflush(stdout); }
            continue;
        }
        if (c == 27) {
            unsigned char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) != 1 || read(STDIN_FILENO, &seq[1], 1) != 1) continue;
            if (seq[0] != '[') continue;
            if (seq[1] == 'A' && hist_count) {
                if (pos > 0) --pos;
                while (len) { fputs("\b \b", stdout); --len; }
                snprintf(buf, cap, "%s", history[pos]);
                len = strlen(buf); fputs(buf, stdout); fflush(stdout);
            } else if (seq[1] == 'B') {
                if (pos < (long)hist_count) ++pos;
                while (len) { fputs("\b \b", stdout); --len; }
                if (pos == (long)hist_count) buf[0] = '\0';
                else snprintf(buf, cap, "%s", history[pos]);
                len = strlen(buf); fputs(buf, stdout); fflush(stdout);
            }
            continue;
        }
        if (c >= 32 && c < 127 && len + 1 < cap) {
            buf[len++] = (char)c; buf[len] = '\0'; putchar(c); fflush(stdout);
        }
    }
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);
    return 1;
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server-ip> <port>\n", argv[0]);
        fprintf(stderr, "Example: %s 127.0.0.1 5050\n", argv[0]);
        return EXIT_FAILURE;
    }
    char *end = NULL;
    long port = strtol(argv[2], &end, 10);
    if (!end || *end || port < 1 || port > 65535) {
        fprintf(stderr, "Invalid port. Use a number from 1 to 65535.\n");
        return EXIT_FAILURE;
    }
    signal(SIGPIPE, SIG_IGN);
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) { perror("socket"); return EXIT_FAILURE; }
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_port = htons((unsigned short)port);
    if (inet_pton(AF_INET, argv[1], &addr.sin_addr) != 1) {
        fprintf(stderr, "Invalid IPv4 address: %s\n", argv[1]);
        close(s); return EXIT_FAILURE;
    }
    if (connect(s, (struct sockaddr *)&addr, sizeof addr) < 0) {
        perror("connect"); close(s); return EXIT_FAILURE;
    }
    history_load();
    puts("Connected to Remote Diagnostics Server. Type 'help' for commands.");
    char command[RM_MAX_LINE], reply[RM_MAX_REPLY + 1];
    for (;;) {
        printf("Client] ");
        fflush(stdout);
        if (!read_command(command, sizeof command)) { putchar('\n'); break; }
        if (!command[0]) continue;
        if (strlen(command) >= RM_MAX_LINE - 1) { puts("Command too long."); continue; }
        history_add(command);
        if (strcmp(command, "history") == 0) { show_history(); continue; }
        if (strcmp(command, "help") == 0) { show_help(); continue; }
        if (send_all(s, command, strlen(command)) != 0 || send_all(s, "\n", 1) != 0) {
            perror("send"); break;
        }
        if (recv_reply(s, reply, sizeof reply) != 0) {
            fprintf(stderr, "Server disconnected or returned an invalid reply.\n"); break;
        }
        puts(reply);
        if (strcmp(command, "exit") == 0) break;
    }
    history_save();
    close(s);
    return EXIT_SUCCESS;
}
