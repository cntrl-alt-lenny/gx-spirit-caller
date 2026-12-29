#ifndef GAME_SOCKET_TYPES_H_
#define GAME_SOCKET_TYPES_H_

#include "../game/message_queues.h"

#include "../game/dns_servers.h"

#include <nitro/cps_soc.h>
#include <nitro/os_message.h>
#include <nitro/os_thread.h>

/* Swaps the bytes between the console's order and the network's. */
#define SWAP16(x) (((x) >> 8) | ((x) << 8))
#define SOC_SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))
#define SOC_SWAP32(x) \
    ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | \
     (((x) << 24) & 0xff000000))

/* ---- Constants ---- */

/* Results below 0. The names say what the code of this library uses them for. */
enum {
    SOCL_ERROR_WOULD_BLOCK = -6, /* cannot be done without waiting */
    SOCL_ERROR_ALREADY_BOUND = -7,
    SOCL_ERROR_BUSY = -26,    /* started, but not finished */
    SOCL_ERROR_INVALID = -28, /* not a socket in use, or not possible with this one */
    SOCL_ERROR_ALREADY_CONNECTED = -30,
    SOCL_ERROR_NO_PACKET = -33, /* no free CommandPacket */
    SOCL_ERROR_TOO_LONG = -35,  /* more than one datagram holds */
    SOCL_ERROR_NOT_OPEN = -39,
    SOCL_ERROR_PIPE_FULL = -42,
    SOCL_ERROR_NO_MEMORY = -49,
    SOCL_ERROR_NOT_CONNECTED = -56,
    SOCL_ERROR_NETWORK = -76 /* connecting or sending failed */
};

/* Socket.type */
enum {
    SOCKET_STREAM = 0,          /* TCP */
    SOCKET_DATAGRAM = 1,        /* UDP */
    SOCKET_DATAGRAM_SENDER = 2, /* (guess) UDP with a send pipe only */
    SOCKET_STREAM_DIRECT = 4    /* TCP, and every read goes through the receive thread */
};

/* Socket.flags */
enum {
    SOCKET_FLAG_OPEN = 0x1,
    SOCKET_FLAG_BOUND = 0x2,     /* a bind, connect or accept command was issued */
    SOCKET_FLAG_CONNECTED = 0x4, /* that command succeeded; set for a bound datagram socket too */
    SOCKET_FLAG_SHUT_DOWN = 0x8,
    SOCKET_FLAG_CLOSING = 0x10,
    SOCKET_FLAG_CLOSED = 0x20,
    SOCKET_FLAG_CONNECT_FAILED = 0x40
};

/* Flags of the read and write functions. */
enum {
    SOCL_READ_PEEK = 0x2, /* leaves the data in the buffer; not for SOCKET_STREAM_DIRECT */
    SOCL_DONT_WAIT = 0x4
};

/* What SOCL_GetStatus returns. */
enum {
    SOCL_STATUS_READABLE = 0x1,
    SOCL_STATUS_WRITABLE = 0x8,
    SOCL_STATUS_CONNECT_FAILED = 0x20,
    SOCL_STATUS_NOT_CONNECTED = 0x40, /* a stream that is neither connected nor connecting */
    SOCL_STATUS_INVALID = 0x80
};

/* CpsSocket.state; 3 and 6 to 9 are steps of opening and closing a TCP connection. */
enum {
    CPS_STATE_CLOSED = 0,
    CPS_STATE_LISTENING = 1,
    CPS_STATE_CONNECTING = 2,
    CPS_STATE_CONNECTED = 4,
    CPS_STATE_DATAGRAM = 10,
    CPS_STATE_PING = 11
};

/* Ethernet, IP and TCP or UDP headers, left free at the start of the send buffer. */
#define SOCKET_STREAM_HEADER_SIZE 0x36
#define SOCKET_DATAGRAM_HEADER_SIZE 0x2a

#define SOCKET_ADDRESS_FAMILY_INET 2

/* ---- Structures ---- */

/* SOCLi_InitSocketBuffer fills it. */
typedef struct SocketBuffer {
    int size;
    char *data; /* NULL when size is 0 */
} SocketBuffer;

/* What CPS_SocRegister gives to a thread. */
typedef struct CpsSocket {
    OSThread *thread; /* 0x00: the thread that uses it; NULL when released */
    int wait;      /* 0x04: thread waits for 1 a connection, 2 stream data, 3 a datagram */
    u8 state;         /* 0x08: CPS_STATE_... */
    u8 secure;        /* 0x09: goes through SSL */
    u16 localPort;    /* 0x0a */
    void *ssl;        /* 0x0c */
    unsigned int connectTick;
    unsigned int localAddress;    /* 0x14 */
    u16 remotePort;               /* 0x18 */
    u16 setRemotePort;        /* 0x1a: as set by Cps_SetSocketEndpoints */
    unsigned int remoteAddress;   /* 0x1c */
    unsigned int initialRemoteAddress; /* 0x20: as set by Cps_SetSocketEndpoints */
    unsigned int receiveSequence, sendSequence;
    u16 peerWindow, peerMss;
    unsigned int peerAck, segmentCount;
    /* 0x38: gets each datagram that no thread waits for. When it returns nonzero, the receive
     * buffer is free again, whether the data was kept or dropped. */
    int (*udpCallback)(void *data, unsigned int size, void *socket);
    SocketBuffer recvBuffer; /* 0x3c */
    int receiveLength;          /* 0x44: bytes in recvBuffer */
    SocketBuffer sendBuffer; /* 0x48 */
    SocketBuffer extraRecvBuffer;
    SocketBuffer writeBuffer; /* 0x58: bytes that CPS_SocWrite sends before its own */
    int writeLength;          /* 0x60: bytes in writeBuffer */
} CpsSocket;                  /* 0x64 */

/* A queue of commands and the thread that runs them. */
typedef struct CommandPipe {
    OSMessageQueue queue; /* 0x00: of CommandPacket *; NULL ends the thread */
    OSThread thread;      /* 0x20 */
    OSMutex mutex;        /* 0xe0 */
} CommandPipe;            /* 0xf8 */

/* A datagram that SOCLi_UdpRecvCallback has stored; the data follows. */
typedef struct ReceivedDatagram {
    struct ReceivedDatagram *next;
    u16 size;
    u16 remotePort;
    unsigned int remoteAddress;
} ReceivedDatagram; /* 0x0c */

typedef struct RecvPipe {
    CommandPipe pipe;
    int consumed;       /* 0xf8: bytes of cps.recvBuffer read but not yet removed */
    u16 consumeLimit;   /* 0xfc: SOCLi_ConsumeBuffer removes them from this count on */
    s8 peek;            /* 0xfe: 1 while a read must leave the data */
    u8 padff;
    ReceivedDatagram *volatile lastDatagram;  /* 0x100 */
    ReceivedDatagram *volatile firstDatagram; /* 0x104 */
    u16 datagramBytes;      /* 0x108: data stored in the list */
    u16 datagramBytesLimit; /* 0x10a */
    OSThreadQueue readers;  /* 0x10c: wait for a datagram */
} RecvPipe;                 /* 0x114 */

typedef struct SendPipe {
    CommandPipe pipe;
    SocketBuffer ring;     /* 0xf8 */
    u16 writeOffset;       /* 0x100: where new data goes */
    u16 readOffset;        /* 0x102: the send thread is done with the data before it */
    OSThreadQueue writers; /* 0x104: wait for room in the ring */
    struct Socket *socket; /* 0x10c: the socket that this pipe was made for */
} SendPipe;                /* 0x110 */

/* SOCLi_GetSizeSocket: 0x80 bytes, then the pipes and the buffers in the same block. */
typedef struct Socket {
    CpsSocket cps;
    RecvPipe *recvPipe; /* 0x64: NULL when there is none */
    SendPipe *sendPipe; /* 0x68: the one of gSoclStartupSocket when this socket has none of its own */
    int result;         /* 0x6c: of the last command */
    volatile s16 flags; /* 0x70: SOCKET_FLAG_...; the pipes' threads change it too */
    s8 blocking;        /* 0x72: 1 waits, 0 does not */
    s8 type;            /* 0x73: SOCKET_... */
    u16 localPort;      /* 0x74 */
    u16 remotePort;     /* 0x76 */
    unsigned int remoteAddress; /* 0x78 */
    struct Socket *next;        /* 0x7c: in gSoclSocketList or gSoclTrashSockets */
} Socket;                       /* 0x80 */

#endif /* GAME_SOCKET_TYPES_H_ */
