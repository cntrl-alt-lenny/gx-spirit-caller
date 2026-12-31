#include "../game/system_start.h"
#include "../game/sockets.h"
#include <nitro/os_sync.h>

#define PROC_MODE_IRQ 0x12 /* the CPU runs an interrupt handler, which cannot wait */

/* Reads data. Returns the bytes copied, for a datagram its full size even when that is more than
 * `size`, or an error below 0. remotePort and remoteAddress can be NULL. They get the sender; a
 * stream sets them only when both are given, SOCKET_STREAM_DIRECT never. */
int SOCLi_ReadFrom(Socket *socket, int buffer, int size, u16 *remotePort,
                   unsigned int *remoteAddress, int flags) {
    RecvPipe *recvPipe;
    int wait;
    int result;

    if (SOCL_SocketIsInvalid((int)socket)) {
        return SOCL_ERROR_INVALID;
    }
    if ((flags & SOCL_DONT_WAIT) || socket->blocking == 0) {
        if (socket->type == SOCKET_STREAM_DIRECT) {
            return SOCL_ERROR_INVALID;
        }
        wait = 0;
    } else {
        if (OS_GetProcMode() == PROC_MODE_IRQ) {
            return SOCL_ERROR_INVALID;
        }
        wait = 1;
    }
    if (!Socket_IsOpen(socket)) {
        return SOCL_ERROR_NOT_OPEN;
    }
    if (Socket_IsStream(socket)) {
        if (!(socket->flags & SOCKET_FLAG_CONNECTED) || (socket->flags & SOCKET_FLAG_SHUT_DOWN)) {
            return SOCL_ERROR_NOT_CONNECTED;
        }
    }
    recvPipe = socket->recvPipe;
    if (!(wait & 1)) {
        if (!OS_TryLockMutex(&recvPipe->pipe.mutex)) {
            return SOCL_ERROR_WOULD_BLOCK;
        }
    } else {
        OS_LockMutex(&recvPipe->pipe.mutex);
    }
    result = SOCLi_ReadAndConsumeBuffer(socket, buffer, size, remotePort, remoteAddress, wait,
                                        flags);
    OS_UnlockMutex(&recvPipe->pipe.mutex);
    return result;
}
