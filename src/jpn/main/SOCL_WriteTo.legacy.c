#include "../game/sockets.h"
#include <nitro/os_sync.h>

/* Queues data for sending. Returns how many bytes were queued, or an error below 0. */
int SOCL_WriteTo(Socket *socket, char *data, int size, u16 remotePort, int remoteAddress,
                 int flags) {
    int result;
    int wait;
    SendPipe *sendPipe;

    if (SOCL_SocketIsInvalid((int)socket) != 0) {
        return SOCL_ERROR_INVALID;
    }
    if (!Socket_IsOpen(socket)) {
        return SOCL_ERROR_NOT_OPEN;
    }
    if (Socket_IsStream(socket)) {
        if (!(socket->flags & SOCKET_FLAG_CONNECTED) || (socket->flags & SOCKET_FLAG_SHUT_DOWN)) {
            return SOCL_ERROR_NOT_CONNECTED;
        }
    }
    sendPipe = socket->sendPipe;
    if ((flags & SOCL_DONT_WAIT) || socket->blocking == 0) {
        if (!OS_TryLockMutex(&sendPipe->pipe.mutex)) {
            return SOCL_ERROR_WOULD_BLOCK;
        }
        wait = 0;
    } else {
        OS_LockMutex(&sendPipe->pipe.mutex);
        wait = 1;
    }
    result = SOCLi_WriteBuffer(socket, data, size, remotePort, remoteAddress, wait);
    OS_UnlockMutex(&sendPipe->pipe.mutex);
    return result;
}
