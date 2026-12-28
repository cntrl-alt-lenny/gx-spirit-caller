#ifndef GAME_SOCKET_ADDRESS_H_
#define GAME_SOCKET_ADDRESS_H_

/* Gs_BindSocket and Gs_ConnectSocket copy the eight bytes before setting the length. */
typedef struct SocketAddress {
    union {
        struct {
            union { unsigned char length, size; };
            unsigned char family;
            unsigned short port;       /* network byte order */
            unsigned int address;      /* network byte order */
        };
        struct { unsigned char bytes[8]; } raw;
    };
} SocketAddress;

typedef struct PollFd {
    int socket;
    short events;
    short revents;
} PollFd;

#endif
