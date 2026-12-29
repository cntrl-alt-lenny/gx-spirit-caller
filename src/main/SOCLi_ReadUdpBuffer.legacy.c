#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

/* The full socket header declares SOCL_SocketIsInvalid with an integer argument. */
enum {
    SOCKET_FLAG_OPEN = 1,
    SOCL_ERROR_WOULD_BLOCK = -6,
    SOCL_ERROR_NOT_CONNECTED = -56
};

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct ReceivedDatagram {
    struct ReceivedDatagram *next;
    u16 size;
    u16 remotePort;
    u32 remoteAddress;
} ReceivedDatagram; /* the data follows */

/* The receive callback can change either end of the datagram queue. */
typedef struct {
    char pad0[0xfe];
    signed char peek;
    char padff;
    ReceivedDatagram *volatile lastDatagram;
    ReceivedDatagram *volatile firstDatagram;
    u16 datagramBytes;
    u16 datagramBytesLimit;
    u32 readers[2];
} RecvPipe;

typedef struct {
    char pad0[0x64];
    RecvPipe *recvPipe;
    char pad68[8];
    short flags; /* bit 0 means open */
} Socket;

typedef struct {
    char pad0[0x1c];
    void (*free)(void *);
} Allocator;

extern Allocator *gSoclConfig;
/* This caller needs the pointer declaration. Passing an integer changes the wait loop. */
extern int SOCL_SocketIsInvalid(Socket *socket);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

static inline int is_open(const Socket *socket) {
    int open = 0;

    if (socket != 0) {
        open = (socket->flags & SOCKET_FLAG_OPEN) != 0;
    }
    return open;
}

/* Return the full datagram size even if the copy was shorter. A peek leaves it queued. */
int SOCLi_ReadUdpBuffer(Socket *socket, void *buffer, int size, u16 *remotePort,
                        u32 *remoteAddress, int wait) {
    RecvPipe *recvPipe = socket->recvPipe;
    ReceivedDatagram *packet = recvPipe->firstDatagram;
    int irq = OS_DisableIrq();
    int result;

    packet = recvPipe->firstDatagram;
    while (packet == 0) {
        if (!(wait & 1)) {
            result = SOCL_ERROR_WOULD_BLOCK;
            break;
        }
        OS_SleepThread(recvPipe->readers);
        if (SOCL_SocketIsInvalid(socket) != 0 || !is_open(socket)) {
            result = SOCL_ERROR_NOT_CONNECTED;
            break;
        }
        packet = recvPipe->firstDatagram;
    }
    if (packet != 0) {
        if (size > packet->size) {
            size = packet->size;
        }
        MI_CpuCopyBytes(packet + 1, buffer, size);
        if (remotePort != 0) {
            *remotePort = packet->remotePort;
        }
        if (remoteAddress != 0) {
            *remoteAddress = packet->remoteAddress;
        }
        result = packet->size;
        if (recvPipe->peek == 0) {
            recvPipe->firstDatagram = packet->next;
            if (packet->next == 0) {
                recvPipe->lastDatagram = 0;
            }
            gSoclConfig->free(packet);
            recvPipe->datagramBytes -= result;
        }
    }
    OS_RestoreIrq(irq);
    return result;
}
