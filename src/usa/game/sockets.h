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

#include "../game/socket_types.h"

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
    u16 extraRecvBufferSize;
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

#include "../game/socket_config.h"

/* An address as the SOC_ functions take it, port and address in network byte order. */
#include "game/socket_address.h"

#include "../game/cps_random.h"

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

/* In halves and bytes, because the DHCP send buffer is not at a multiple of 4. */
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

extern void *gSoclCommandPacketBuffer;       /* the block of the command packets */
extern SocketSettings gSoclSocketConfig; /* settings of a stream socket */
extern SocketSettings gSoclDatagramSocketConfig;     /* settings of a datagram socket */

#include "../game/cps_addresses.h"
extern unsigned int gDhcpRetryDelay;    /* seconds; dhcp_request_server halves it after a failure */
extern unsigned int gDhcpLeaseTime;    /* the lease time in seconds */
#include "../game/cps_link.h"

/* ---- Functions ---- */

/* Copies bytes. */
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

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
unsigned int SOCL_GetHostID(void);

int SOCLi_RoundUp4(int size);
int SOCLi_GetSizeCommandPipe(CommandPipeSettings *settings);
int SOCLi_GetSizeSocket(SocketSettings *settings);
void *SOCLi_InitCommandPipe(void *buffer, CommandPipe *pipe, CommandPipeSettings *settings);
/* `descriptor` is a SocketBuffer. Returns the address behind the buffer. */
char *SOCLi_InitSocketBuffer(char *buffer, SocketBuffer *descriptor, int size);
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
unsigned int CPS_SocWrite(unsigned char *data, int size);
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

extern SocketSettings gSoclStartupSocketConfig;

#endif
