/* game/sockets.h: the sockets of the Wi-Fi library, its DNS lookup and its DHCP client.
 *
 * Three layers. SOC_ functions take addresses in network byte order. SOCL_ functions work on a
 * Socket, in the console's byte order. CPS_ functions are the TCP/IP code; they work on the
 * CpsSocket that the running thread has registered.
 *
 * A Socket has up to two command pipes, each with a thread of its own: one receives, one sends.
 * SOCL_ functions put a CommandPacket into a pipe, and the pipe's thread runs its callback.
 *
 * Worked out from this game's own code; packet layouts are those of the public protocols. */
#ifndef GAME_SOCKETS_H_
#define GAME_SOCKETS_H_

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
    int waiting;      /* 0x04: thread waits for 1 a connection, 2 stream data, 3 a datagram */
    u8 state;         /* 0x08: CPS_STATE_... */
    u8 secure;        /* 0x09: goes through SSL */
    u16 localPort;    /* 0x0a */
    void *ssl;        /* 0x0c */
    u8 unk10[4];
    unsigned int localAddress;    /* 0x14 */
    u16 remotePort;               /* 0x18 */
    u16 initialRemotePort;        /* 0x1a: as set by Cps_SetSocketEndpoints */
    unsigned int remoteAddress;   /* 0x1c */
    unsigned int initialRemoteAddress; /* 0x20: as set by Cps_SetSocketEndpoints */
    u8 unk24[0x14];
    /* 0x38: gets each datagram that no thread waits for. When it returns nonzero, the receive
     * buffer is free again, whether the data was kept or dropped. */
    int (*udpCallback)(void *data, unsigned int size, void *socket);
    SocketBuffer recvBuffer; /* 0x3c */
    int recvLength;          /* 0x44: bytes in recvBuffer */
    SocketBuffer sendBuffer; /* 0x48 */
    SocketBuffer unk50;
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

typedef struct CommandPipeSettings {
    u16 stackSize;
    u8 priority;
    u8 queueLength;
} CommandPipeSettings;

/* What SOCL_CreateSocket is given. */
typedef struct SocketSettings {
    s8 type;                  /* 0x00 */
    s8 blocking;              /* 0x01 */
    u16 recvBufferSize;       /* 0x02: 0 for no receive pipe */
    u16 consumeLimit;         /* 0x04 */
    u16 sendBufferSize;       /* 0x06: 0 to use the send pipe of gSoclStartupSocket */
    u16 unk08;                /* 0x08: size of cps.unk50 */
    u16 writeBufferSize;      /* 0x0a */
    u16 ringSize;             /* 0x0c */
    u16 datagramBytesLimit;   /* 0x0e */
    CommandPipeSettings recv; /* 0x10 */
    CommandPipeSettings send; /* 0x14 */
} SocketSettings;             /* 0x18 */

typedef struct CommandPacket CommandPacket;
typedef int (*CommandCallback)(CommandPacket *packet);

/* 0x2c bytes: SOCLi_StartupCommandPacketQueue makes the stock. */
struct CommandPacket {
    CommandCallback callback;
    Socket *socket;        /* 0x04 */
    OSMessageQueue *reply; /* 0x08: gets the callback's result, or NULL */
    s8 socketType;         /* 0x0c */
    /* 0x0d: bit 0 waits for room in the pipe. With exactly 1 the SOCLi_ExecCommandPacket...
     * functions wait for the result too. */
    s8 wait;
    u8 pad0e[2];
    union {
        struct {
            u16 localPort;              /* 0x10 */
            u16 remotePort;             /* 0x12 */
            unsigned int remoteAddress; /* 0x14 */
        } bind;
        struct {
            u16 localPort; /* 0x10 */
            u8 pad12[2];
            u16 *remotePort;             /* 0x14: out */
            unsigned int *remoteAddress; /* 0x18: out */
        } accept;
        struct {
            int buffer;                  /* 0x10: the address of the caller's buffer */
            int size;                    /* 0x14 */
            u16 *remotePort;             /* 0x18: out */
            unsigned int *remoteAddress; /* 0x1c: out */
        } read;
        /* The ring's data in two parts, the second one empty unless the data wraps around. */
        struct {
            char *first;     /* 0x10 */
            int firstSize;   /* 0x14 */
            char *second;    /* 0x18 */
            int secondSize;  /* 0x1c */
            u16 endOffset;   /* 0x20: becomes SendPipe.readOffset */
            u8 pad22[2];
            u16 localPort;              /* 0x24 */
            u16 remotePort;             /* 0x26 */
            unsigned int remoteAddress; /* 0x28: 0 keeps the socket's endpoints */
        } write;
    } args;
};

/* What SOCL_Startup is given. SOC_Startup builds it in gSocStartupConfig, 0x38 bytes. */
typedef struct SoclConfig {
    int useDhcp;               /* 0x00 */
    unsigned int address;      /* 0x04: this and the next four count without DHCP */
    unsigned int subnetMask;   /* 0x08 */
    unsigned int gateway;      /* 0x0c */
    unsigned int nameServers[2]; /* 0x10 */
    void *(*alloc)(unsigned int size); /* 0x18 */
    void (*free)(void *block);   /* 0x1c */
    int commandPacketCount;      /* 0x20 */
    int receiveBufferSize;       /* 0x24: 0 for the default; packets of all sockets arrive there */
    void *receiveBuffer;         /* 0x28: NULL: it is allocated */
    int unk2c;                   /* 0x2c: 0 for 11; goes to CPS_SetThreadPriority */
    int unk30;                   /* 0x30: 0 for 0x240; less 0x28 it becomes gCpsMss */
    int streamRecvBufferSize; /* 0x34: 0 for the default */
} SoclConfig;

/* An address as the SOC_ functions take it, port and address in network byte order. */
typedef struct SocketAddress {
    u8 size; /* 8 */
    u8 family;
    u16 port;
    unsigned int address;
} SocketAddress;

/* A random number is the high word of state = multiplier * state + increment. */
typedef struct CpsRandom {
    u64 state;
    u64 multiplier;
    u64 increment;
} CpsRandom;

/* ---- DHCP ---- */

#define DHCP_CLIENT_PORT 68
#define DHCP_SERVER_PORT 67
#define DHCP_MESSAGE_SIZE 300 /* shorter messages are padded to this size */
#define DHCP_REPLY 2          /* DhcpMessage.op of an answer */

enum {
    DHCP_OPTION_SUBNET_MASK = 1,
    DHCP_OPTION_ROUTER = 3,
    DHCP_OPTION_NAME_SERVERS = 6,
    DHCP_OPTION_HOST_NAME = 12,
    DHCP_OPTION_LEASE_TIME = 51,
    DHCP_OPTION_MESSAGE_TYPE = 53,
    DHCP_OPTION_SERVER_ID = 54,
    DHCP_OPTION_PARAMETER_LIST = 55,
    DHCP_OPTION_CLIENT_ID = 61,
    DHCP_OPTION_END = 0xff
};

/* Values of DHCP_OPTION_MESSAGE_TYPE. */
enum {
    DHCP_OFFER = 2,
    DHCP_ACK = 5,
    DHCP_RELEASE = 7
};

/* dhcp_request_server and dhcp_send_request */
enum {
    DHCP_REQUEST_OFFERED = 0, /* take the address that the server has offered */
    DHCP_REQUEST_RENEW = 1,   /* ask the server of the lease */
    DHCP_REQUEST_REBIND = 2   /* ask any server */
};

/* What dhcp_analyze_response returns. */
enum {
    DHCP_RESPONSE_NONE = 0,
    DHCP_RESPONSE_OFFER = 1,
    DHCP_RESPONSE_ACK = 2,
    DHCP_RESPONSE_OTHER = 3
};

/* In halves and bytes, because the buffer gDhcpSendBuffer is not at a multiple of 4. */
typedef struct DhcpMessage {
    u8 op;                /* 0x00 */
    u8 hardwareType;      /* 0x01 */
    u8 hardwareSize;      /* 0x02 */
    u8 hops;              /* 0x03 */
    u16 transactionId[2]; /* 0x04 */
    u16 seconds;          /* 0x08 */
    u16 flags;            /* 0x0a */
    u16 clientAddress[2]; /* 0x0c */
    u8 yourAddress[4];    /* 0x10: the address that the server gives */
    u8 serverAddress[4];  /* 0x14 */
    u8 relayAddress[4];   /* 0x18 */
    u8 hardwareAddress[16]; /* 0x1c */
    u8 serverName[64];      /* 0x2c */
    u8 bootFile[128];       /* 0x6c */
    u8 cookie[4];           /* 0xec: 0x63 0x82 0x53 0x63 */
    u8 options[0x3c];       /* 0xf0: a received message can have more */
} DhcpMessage;

/* ---- Data ---- */

extern SoclConfig *gSoclConfig; /* the configuration in use, or NULL */
/* Made at startup; its send pipe serves sockets without one. SOCL_ERROR_NO_MEMORY (-49) if making it
 * failed. */
extern Socket *gSoclStartupSocket;
extern void *gSoclCommandPacketBuffer;       /* the block of the command packets */
extern OSMessageQueue gSoclCommandPacketQueue; /* the free command packets */
extern SocketSettings gSoclSocketConfig; /* settings of a stream socket */
extern SocketSettings gSoclDatagramSocketConfig;     /* settings of a datagram socket */

extern unsigned int gOwnIpAddress;
extern unsigned int gSubnetMask;    /* the subnet mask */
extern unsigned int gDhcpServerAddress;    /* the DHCP server */
extern unsigned int gGatewayIpAddress;    /* the gateway */
extern unsigned int gDhcpRequestedIpAddress;    /* the address that the DHCP server has offered */
extern unsigned int gDhcpRetryDelay;    /* seconds; dhcp_request_server halves it after a failure */
extern unsigned int gDhcpLeaseTime;    /* the lease time in seconds */
extern unsigned int gDnsServers[2]; /* the name servers */
extern CpsRandom gCpsRandom;
extern u8 gOwnMacAddress[];             /* the console's own MAC address */
extern int (*gCpsLinkIsOnFunc)(void);     /* 0 when the wireless link is down */
extern u8 gDhcpSendBuffer[];             /* the DHCP message to send */

/* ---- Functions ---- */

/* Copies bytes. */
extern void func_02094688(const void *src, void *dst, unsigned int size);

/* 1 unless the socket is in the list of sockets in use. */
int SOCL_SocketIsInvalid(int socket);
/* 1 when the socket is closed, but its memory not yet freed. */
int SOCL_SocketIsInTrash(int socket);

/* Return a socket, or an error below 0. */
int SOCL_CreateSocket(SocketSettings *settings);
int SOCL_Accept(Socket *socket, u16 *remotePort, unsigned int *remoteAddress);

int SOCL_Bind(Socket *socket, u16 port);
int SOCL_ListenAccept(Socket *socket, u16 *remotePort, unsigned int *remoteAddress);
unsigned int SOCL_Resolve(char *name);
int SOCL_GetHostID(void);

int SOCLi_RoundUp4(int size);
int SOCLi_GetSizeCommandPipe(CommandPipeSettings *settings);
int SOCLi_GetSizeSocket(SocketSettings *settings);
void *SOCLi_InitCommandPipe(void *buffer, CommandPipe *pipe, CommandPipeSettings *settings);
/* `descriptor` is a SocketBuffer. Returns the address behind the buffer. */
int SOCLi_InitSocketBuffer(int buffer, int *descriptor, int size);
char *SOCLi_InitSocket(Socket *socket, SocketSettings *settings);
Socket *SOCLi_StartupSocket(SocketSettings *settings);

/* Unlinks from the sockets in use. */
int SOCLi_UnregisterOpenSocket(int socket);
/* Adds to the closed sockets whose memory is to be freed. */
void SOCLi_AddSocketToTrash(struct Socket *socket);
/* Adds to the sockets in use. */
void SOCLi_AddOpenSocket(struct Socket *socket);

/* NULL when there is no free packet; with bit 0 of wait it waits for one. */
CommandPacket *SOCLi_CreateCommandPacket(CommandCallback callback, Socket *socket, int wait);
void SOCLi_FreeCommandPacket(CommandPacket *packet);
void SOCLi_CommandPacketHandler(CommandPipe *pipe);
/* Takes a free packet; NULL when there is none and wait is 0. */
CommandPacket *SOCLi_AllocCommandPacket(int wait);
/* Sends the packet; with packet->wait 1 it returns the callback's result. */
int SOCLi_ExecCommandPacket(void *pipe, CommandPacket *packet);
/* Returns 0 or SOCL_ERROR_PIPE_FULL; the packet is freed then. */
int SOCLi_SendCommandPacket(void *pipe, CommandPacket *packet);
/* The first three wait for the callback's result and return it when packet->wait is 1; the last
 * only queues the packet. The first two use the pipe of that name, the others the receive pipe, or
 * the send pipe when there is no receive pipe. */
int SOCLi_ExecCommandPacketInRecvPipe(Socket *socket, CommandPacket *packet);
int SOCLi_ExecCommandPacketInSendPipe(Socket *socket, CommandPacket *packet);
int SOCLi_ExecCommandPacketInCtrlPipe(Socket *socket, CommandPacket *packet);
int SOCLi_SendCtrlCommandPacket(Socket *socket, CommandPacket *packet);

int SOCLi_CreateSocketCallBack(CommandPacket *packet);
int SOCLi_ListenAcceptCallBack(CommandPacket *packet);
int SOCLi_BindCallBack(CommandPacket *packet);
int SOCLi_ConsumeCallBack(CommandPacket *packet);
int SOCLi_WriteCallBack(CommandPacket *packet);
int SOCLi_ShutdownCallBack(CommandPacket *packet);
int SOCLi_CloseCallBack(CommandPacket *packet);
/* CpsSocket.udpCallback of a datagram socket. */
int SOCLi_UdpRecvCallback(void *data, unsigned int size, void *socket);

int SOCLi_ExecBindCommand(Socket *socket);

/* Returns how many bytes it removed. */
int SOCLi_ConsumeCPSBuffer(Socket *socket);
/* The read functions take the address of the caller's buffer as a number. */
int SOCLi_ConsumeBuffer(Socket *socket);
int SOCLi_CopyCPSBuffer(Socket *socket, int buffer, int size, u16 *remotePort,
                        unsigned int *remoteAddress);
int SOCLi_ExecReadCommand(Socket *socket, int buffer, int size, u16 *remotePort,
                          unsigned int *remoteAddress);
int SOCLi_ReadUdpBuffer(Socket *socket, void *buffer, int size, u16 *remotePort,
                        unsigned int *remoteAddress, int wait);
int SOCLi_ReadBuffer(Socket *socket, int buffer, int size, u16 *remotePort,
                     unsigned int *remoteAddress, int wait);
int SOCLi_ReadAndConsumeBuffer(Socket *socket, int buffer, int size, u16 *remotePort,
                               unsigned int *remoteAddress, int wait, int flags);
int SOCLi_ReadFrom(Socket *socket, int buffer, int size, u16 *remotePort,
                   unsigned int *remoteAddress, int flags);
int SOCLi_GetReadBufferOccpiedSize(Socket *socket);

/* Moves up to `size` bytes of a write command to dst and returns how many. */
int SOCLi_MemCpy(char *dst, int size, CommandPacket *packet);
int SOCLi_GetOptimumSendBufLen(int size);
int SOCLi_GetWriteBufferFreeSize(Socket *socket);
int SOCLi_AllocWriteBuffer(Socket *socket, int requested, int minimum, int *offset, int wait);
int SOCLi_ExecWriteCommand(Socket *socket, char *data, int size, int offset, u16 remotePort,
                           int remoteAddress, int wait);
int SOCLi_WriteBuffer(Socket *socket, char *data, int size, u16 remotePort, int remoteAddress,
                      int wait);

/* CPS_ functions that <nitro/cps_soc.h> does not have. */
void CPS_SocRegister(CpsSocket *socket);
void CPS_SocDup(OSThread *thread);
void CPS_SetUdpCallback(int callback);
void CPS_TcpListen(void);
int CPS_TcpConnect(void); /* 0 when connected */
void CPS_TcpShutdown(void);
void CPS_TcpClose(void);
/* Returns the remote address, or 0 when the state is neither connected nor datagram. */
int CPS_SocWho(u16 *remotePort, int *localAddress);
int CPS_SocGetLength(void);
u8 *CPS_SocRead(int *length); /* waits; returns the unread data, or NULL */
unsigned int CPS_SocWrite(int data, int size);
unsigned short CPS_SocGetEport(void); /* a free port number */
/* localPort 0 takes a free one. */
void Cps_SetSocketEndpoints(int localPort, int remotePort, int remoteAddress);
void Cps_YieldOrSleep(void);

unsigned int CPS_Resolve(char *name);
int resolve_sub(char *name, int server, int id);
int resolve_common(u8 *name, int type, int id, void *out, unsigned int capacity);

u8 *dhcp_setcommon(u8 *buffer, int messageType, unsigned int *transactionId);
unsigned int dhcp_send_request(int mode); /* returns the transaction number */
int dhcp_analyze_response(unsigned int transactionId, int attempt);
/* Fills up to `minimum` bytes and returns the end. */
int pad_mem(int value, unsigned int minimum, int dst, unsigned int used);

/* ---- Tests on a socket ---- */

static inline int Socket_IsOpen(const Socket *socket) {
    int open = 0;

    if (socket != 0) {
        open = (socket->flags & SOCKET_FLAG_OPEN) != 0;
    }
    return open;
}

static inline int Socket_IsStream(const Socket *socket) {
    int stream = 1;

    if (socket->type != SOCKET_STREAM) {
        if (socket->type != SOCKET_STREAM_DIRECT) {
            stream = 0;
        }
    }
    return stream;
}

#endif
