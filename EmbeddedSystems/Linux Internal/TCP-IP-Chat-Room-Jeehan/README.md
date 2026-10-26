# TCP/IP Chat Room

Linux Internals project implementing a concurrent TCP/IP chat application in C.

## Features

- TCP client-server communication
- Server listens on port 6333
- Concurrent clients using POSIX threads
- User registration
- Username/password authentication
- Online-user notification
- Single/private chat
- Group chat
- Logout and offline notification
- File-based user database

## Build

```bash
make
```

Or manually:

```bash
gcc -Wall -Wextra -pthread server.c server_fun.c -o server
gcc -Wall -Wextra -pthread client.c -o client
```

## Run

Open one terminal and start the server:

```bash
./server
```

Open additional terminals for clients:

```bash
./client
```

For local testing, all clients connect to:

```text
127.0.0.1:6333
```

## Test accounts

The supplied database initially contains:

```text
Username: jeehan
Password: 1234
```

You can also choose REGISTER from a client and create additional accounts.

## Demonstration

Use at least three terminals:

1. Start the server.
2. Register/login Client 1.
3. Register/login Client 2.
4. Register/login Client 3.
5. Verify online notifications.
6. Test group chat.
7. Test single chat.
8. Exit one client and verify the offline notification on the others.

## Files

- `server.c` - server socket and concurrent client handling
- `server_fun.c` - authentication, user database and chat operations
- `server.h` - server structures, constants and declarations
- `client.c` - client UI, chat and receive thread
- `client.h` - client structures, constants and declarations
- `details.txt` - registered-user database
- `Makefile` - build commands
