# TFTP Project

Build:
    make

Server:
    ./server 6969

GET from client:
    ./client 127.0.0.1 6969 remote.txt downloaded.txt get

PUT from client:
    ./client 127.0.0.1 6969 local.txt uploaded.txt put

Clean:
    make clean
