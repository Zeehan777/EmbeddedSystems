# TCP/IP Based Remote Management Solution

Linux Internals Project — Emertxe-style requirements.

## Features

- TCP client and concurrent pthread-based server.
- Configurable server port and client IPv4 address/port.
- `get-mem`, `get-cpu-usage`, `get-ports-used`, `get-open-fd`, and `kill`.
- Client-side `help`, `history`, Up/Down arrow command navigation, and persistent `.remote_history` (last 50 commands).
- One Makefile builds both executables.

## Build

```sh
make
```

The project uses Linux `/proc` and standard POSIX APIs. No external libraries are required beyond pthreads.

## Run locally

Terminal 1:
```sh
./server 5050
```

Terminal 2:
```sh
./client 127.0.0.1 5050
```

Then try:
```text
help
get-mem bash
get-cpu-usage bash
get-open-fd bash
get-ports-used bash
history
exit
```

Use the exact process name shown in `/proc/<pid>/comm`. If multiple processes have the same name, the diagnostic commands report ambiguity rather than selecting one arbitrarily.

## Run across two Linux machines

1. Start `./server 5050` on the remote machine.
2. Ensure the network/firewall permits TCP port 5050 from the client machine.
3. Run `./client <server-ipv4-address> 5050` on the client.
4. Restrict network access to trusted hosts. This teaching project has no authentication or encryption and should not be exposed to the public internet.

## Notes and limitations

- `get-mem` reports resident memory (`VmRSS`) from `/proc/<pid>/status`.
- `get-cpu-usage` reports accumulated user + system CPU time since process start. It does not claim to be an instantaneous percentage.
- Port reporting maps socket inode references in `/proc/<pid>/fd` to available TCP/UDP kernel tables. Permissions and Linux namespace configuration may limit results.
- `kill` sends SIGTERM to one uniquely matched process. It does not force-kill with SIGKILL. Linux permissions apply; use caution.
- Process matching uses the exact `/proc/<pid>/comm` name. Names containing spaces are not supported.
- Command history is stored in `.remote_history` in the directory from which the client is run.
- This project does not implement authentication, TLS, or access control. Use only in a trusted lab network.
