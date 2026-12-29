#include "../game/socket_types.h"
#include "../game/socket_config.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

/* Passing an integer as declared in sockets.h changes the wait loop. */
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
                        unsigned int *remoteAddress, int wait) {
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
        OS_SleepThread(&recvPipe->readers);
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
