
#define _POSIX_C_SOURCE 200809L
#include "process_info.h"
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define OUT_APPEND(...) do { \
    size_t _used = strlen(out); \
    if (_used < cap) { \
        (void)snprintf(out + _used, cap - _used, __VA_ARGS__); \
    } \
} while (0)

static int safe_name(const char *s)
{
    if (!s || !*s || strlen(s) > 255) return 0;

    for (const unsigned char *p = (const unsigned char *)s; *p; ++p) {
        if (!(isalnum(*p) || *p == '_' || *p == '-' ||
              *p == '.' || *p == '+')) {
            return 0;
        }
    }

    return 1;
}

static int read_comm(pid_t pid, char *out, size_t cap)
{
    char path[64];

    snprintf(path, sizeof path, "/proc/%ld/comm", (long)pid);

    FILE *f = fopen(path, "r");
    if (!f) return -1;

    if (!fgets(out, (int)cap, f)) {
        fclose(f);
        return -1;
    }

    fclose(f);
    out[strcspn(out, "\r\n")] = '\0';

    return 0;
}

static int find_pids(const char *name, pid_t *pids,
                     size_t max, size_t *count)
{
    DIR *d = opendir("/proc");
    struct dirent *de;

    *count = 0;

    if (!d) return -1;

    while ((de = readdir(d)) != NULL) {
        char *end = NULL;
        long v = strtol(de->d_name, &end, 10);

        if (!de->d_name[0] || !end || *end || v <= 0) {
            continue;
        }

        char comm[256];

        if (read_comm((pid_t)v, comm, sizeof comm) == 0 &&
            strcmp(comm, name) == 0) {
            if (*count < max) {
                pids[(*count)++] = (pid_t)v;
            }
        }
    }

    closedir(d);
    return 0;
}

static int get_single_pid(const char *name, pid_t *pid,
                          char *out, size_t cap)
{
    pid_t pids[128];
    size_t count = 0;

    if (!safe_name(name)) {
        snprintf(out, cap,
                 "Invalid process name. Use the exact process name without spaces.");
        return -1;
    }

    if (find_pids(name, pids, 128, &count) != 0) {
        snprintf(out, cap, "Unable to inspect /proc.");
        return -1;
    }

    if (count == 0) {
        snprintf(out, cap,
                 "No running process found with name '%s'.", name);
        return -1;
    }

    if (count > 1) {
        snprintf(out, cap,
                 "Found %zu processes named '%s'. This command requires a unique process name; PIDs:",
                 count, name);

        size_t used = strlen(out);

        for (size_t i = 0; i < count && i < 12 &&
             used + 32 < cap; ++i) {
            int n = snprintf(out + used, cap - used,
                             " %ld", (long)pids[i]);

            if (n < 0 || (size_t)n >= cap - used) break;

            used += (size_t)n;
        }

        return -1;
    }

    *pid = pids[0];
    return 0;
}

static int read_status_value(pid_t pid, const char *key,
                             char *value, size_t cap)
{
    char path[64], line[256];

    snprintf(path, sizeof path, "/proc/%ld/status", (long)pid);

    FILE *f = fopen(path, "r");
    if (!f) return -1;

    int found = -1;

    while (fgets(line, sizeof line, f)) {
        size_t k = strlen(key);

        if (strncmp(line, key, k) == 0) {
            char *p = line + k;

            while (*p == ' ' || *p == '\t') {
                ++p;
            }

            snprintf(value, cap, "%s", p);
            value[strcspn(value, "\r\n")] = '\0';
            found = 0;
            break;
        }
    }

    fclose(f);
    return found;
}

static int do_mem(pid_t pid, char *out, size_t cap)
{
    char value[128];

    if (read_status_value(pid, "VmRSS:", value, sizeof value) != 0) {
        snprintf(out, cap,
                 "Unable to read memory information (process may have exited or access is denied).");
        return -1;
    }

    snprintf(out, cap, "PID %ld resident memory: %s",
             (long)pid, value);

    return 0;
}

static int do_cpu(pid_t pid, char *out, size_t cap)
{
    char path[64], line[4096];

    snprintf(path, sizeof path, "/proc/%ld/stat", (long)pid);

    FILE *f = fopen(path, "r");

    if (!f || !fgets(line, sizeof line, f)) {
        if (f) fclose(f);

        snprintf(out, cap,
                 "Unable to read CPU information (process may have exited or access is denied).");
        return -1;
    }

    fclose(f);

    char *rparen = strrchr(line, ')');

    if (!rparen || rparen[1] != ' ') {
        snprintf(out, cap,
                 "Could not parse /proc process statistics.");
        return -1;
    }

    char *save = NULL;
    char *tok = strtok_r(rparen + 2, " ", &save);

    unsigned long long utime = 0;
    unsigned long long stime = 0;
    int field = 3;

    while (tok) {
        if (field == 14) {
            utime = strtoull(tok, NULL, 10);
        }

        if (field == 15) {
            stime = strtoull(tok, NULL, 10);
            break;
        }

        ++field;
        tok = strtok_r(NULL, " ", &save);
    }

    long ticks = sysconf(_SC_CLK_TCK);
    if (ticks <= 0) ticks = 100;

    snprintf(out, cap,
             "PID %ld CPU time used since start: %.2f seconds (user + system); instantaneous CPU percentage is not sampled.",
             (long)pid,
             (double)(utime + stime) / (double)ticks);

    return 0;
}

static int do_fds(pid_t pid, char *out, size_t cap)
{
    char path[64], target[512];

    out[0] = '\0';

    snprintf(path, sizeof path, "/proc/%ld/fd", (long)pid);

    DIR *d = opendir(path);

    if (!d) {
        snprintf(out, cap,
                 "Unable to open process file descriptors: %s",
                 strerror(errno));
        return -1;
    }

    OUT_APPEND("Open file descriptors for PID %ld:\n", (long)pid);

    struct dirent *de;
    int total = 0;

    while ((de = readdir(d)) != NULL) {
        if (!isdigit((unsigned char)de->d_name[0])) {
            continue;
        }

        char fpath[512];

        snprintf(fpath, sizeof fpath, "%s/%s",
                 path, de->d_name);

        ssize_t n = readlink(fpath, target, sizeof target - 1);

        if (n < 0) {
            snprintf(target, sizeof target,
                     "(unavailable: %s)", strerror(errno));
        } else {
            target[n] = '\0';
        }

        OUT_APPEND("  fd %s -> %s\n", de->d_name, target);
        ++total;

        if (strlen(out) + 256 >= cap) break;
    }

    closedir(d);

    OUT_APPEND("Total listed: %d\n", total);

    return 0;
}

static int do_ports(pid_t pid, char *out, size_t cap)
{
    char fdpath[64], linkpath[512], target[256];
    char inodes[512][32];
    size_t inode_count = 0;

    out[0] = '\0';

    snprintf(fdpath, sizeof fdpath,
             "/proc/%ld/fd", (long)pid);

    DIR *d = opendir(fdpath);

    if (!d) {
        snprintf(out, cap,
                 "Unable to inspect process sockets: %s",
                 strerror(errno));
        return -1;
    }

    struct dirent *de;

    while ((de = readdir(d)) != NULL && inode_count < 512) {
        if (!isdigit((unsigned char)de->d_name[0])) {
            continue;
        }

        snprintf(linkpath, sizeof linkpath, "%s/%s",
                 fdpath, de->d_name);

        ssize_t n = readlink(linkpath, target, sizeof target - 1);

        if (n < 0) continue;

        target[n] = '\0';

        if (strncmp(target, "socket:[", 8) == 0) {
            char *end = strchr(target + 8, ']');

            if (end) {
                *end = '\0';

                snprintf(inodes[inode_count],
                         sizeof inodes[0], "%s", target + 8);

                ++inode_count;
            }
        }
    }

    closedir(d);

    if (inode_count == 0) {
        snprintf(out, cap,
                 "No socket file descriptors found for PID %ld (or permissions prevent inspection).",
                 (long)pid);
        return 0;
    }

    OUT_APPEND("Socket ports for PID %ld (local ports; TCP/UDP tables):\n",
               (long)pid);

    const char *tables[] = {
        "/proc/net/tcp",
        "/proc/net/tcp6",
        "/proc/net/udp",
        "/proc/net/udp6"
    };

    int found = 0;

    for (size_t t = 0;
         t < sizeof tables / sizeof tables[0]; ++t) {
        FILE *f = fopen(tables[t], "r");

        if (!f) continue;

        char line[512];
        (void)fgets(line, sizeof line, f);

        while (fgets(line, sizeof line, f)) {
            unsigned int local_port = 0;

            char local_addr[128], rem_addr[128], state[16];
            char txrx[64], trtm[64], retr[32];
            char uid[32], timeout[32], inode[32];

            int fields = sscanf(
                line,
                " %*d: %127s %127s %15s %63s %63s %31s %31s %31s %31s",
                local_addr, rem_addr, state, txrx, trtm,
                retr, uid, timeout, inode
            );

            if (fields < 9) continue;

            char *colon = strchr(local_addr, ':');
            if (!colon) continue;

            (void)sscanf(colon + 1, "%x", &local_port);

            for (size_t i = 0; i < inode_count; ++i) {
                if (strcmp(inode, inodes[i]) == 0) {
                    OUT_APPEND("  %s port %u state %s inode %s\n",
                               tables[t], local_port, state, inode);
                    ++found;
                    break;
                }
            }

            if (strlen(out) + 200 >= cap) break;
        }

        fclose(f);
    }

    if (!found) {
        OUT_APPEND("No matching ports found in accessible kernel tables.\n");
    }

    return 0;
}

int process_command(const char *request, char *reply,
                    unsigned long reply_cap)
{
    char cmd[64] = {0};
    char name[256] = {0};
    char extra[32] = {0};
    pid_t pid;

    if (!request || !reply || reply_cap == 0) {
        return -1;
    }

    reply[0] = '\0';

    if (sscanf(request, "%63s %255s %31s",
               cmd, name, extra) < 1) {
        snprintf(reply, reply_cap, "Empty command.");
        return -1;
    }

    if (strcmp(cmd, "help") == 0) {
        snprintf(reply, reply_cap,
            "Remote commands:\n"
            "  get-mem <process-name>       Resident memory usage\n"
            "  get-cpu-usage <process-name> CPU time since process start\n"
            "  get-ports-used <process-name> Socket ports used by process\n"
            "  get-open-fd <process-name>    Open file descriptors\n"
            "  kill <process-name>           Send SIGTERM to a uniquely matched process\n"
            "  help                          Show this help\n"
            "  exit                          Disconnect client\n");
        return 0;
    }

    if (strcmp(cmd, "exit") == 0) {
        snprintf(reply, reply_cap, "Goodbye.");
        return 0;
    }

    if (strcmp(cmd, "get-mem") != 0 &&
        strcmp(cmd, "get-cpu-usage") != 0 &&
        strcmp(cmd, "get-ports-used") != 0 &&
        strcmp(cmd, "get-open-fd") != 0 &&
        strcmp(cmd, "kill") != 0) {
        snprintf(reply, reply_cap,
                 "Unknown command. Type 'help' for supported commands.");
        return -1;
    }

    if (!name[0] || extra[0]) {
        snprintf(reply, reply_cap,
                 "Usage: %s <process-name>", cmd);
        return -1;
    }

    if (get_single_pid(name, &pid, reply, reply_cap) != 0) {
        return -1;
    }

    if (strcmp(cmd, "get-mem") == 0) {
        return do_mem(pid, reply, reply_cap);
    }

    if (strcmp(cmd, "get-cpu-usage") == 0) {
        return do_cpu(pid, reply, reply_cap);
    }

    if (strcmp(cmd, "get-open-fd") == 0) {
        return do_fds(pid, reply, reply_cap);
    }

    if (strcmp(cmd, "get-ports-used") == 0) {
        return do_ports(pid, reply, reply_cap);
    }

    if (strcmp(cmd, "kill") == 0) {
        if (pid == getpid() || pid == getppid()) {
            snprintf(reply, reply_cap,
                     "Refusing to terminate the server or its parent process.");
            return -1;
        }

        if (kill(pid, SIGTERM) == 0) {
            snprintf(reply, reply_cap,
                     "SIGTERM sent to '%s' (PID %ld).",
                     name, (long)pid);
        } else {
            snprintf(reply, reply_cap,
                     "Failed to terminate PID %ld: %s",
                     (long)pid, strerror(errno));
            return -1;
        }

        return 0;
    }

    snprintf(reply, reply_cap, "Command could not be handled.");
    return -1;
}