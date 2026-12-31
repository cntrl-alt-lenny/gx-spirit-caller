#include "../game/socket_service.h"
#include "../game/sockets.h"
#include <nitro/os_irq.h>

/* Returns SOCL_STATUS_... bits. A stream whose connection is over loses its connected flag here,
 * once all its data has been read. */
int SOCL_GetStatus(Socket *socket) {
    int status = 0;

    if (SOCL_SocketIsInvalid((int)socket) != 0) {
        status |= SOCL_STATUS_INVALID;
    } else {
        if ((socket->flags & SOCKET_FLAG_CONNECT_FAILED) != 0) {
            status |= SOCL_STATUS_CONNECT_FAILED;
        }

        if (socket->type == SOCKET_DATAGRAM || (socket->flags & SOCKET_FLAG_CONNECTED) != 0) {
            int irq = OS_DisableIrq();
            if (SOCLi_GetReadBufferOccpiedSize(socket) > 0) {
                status |= SOCL_STATUS_READABLE;
            }
            if (SOCLi_GetWriteBufferFreeSize(socket) > 0) {
                status |= SOCL_STATUS_WRITABLE;
            }
            OS_RestoreIrq(irq);
        }

        if (Socket_IsStream(socket)) {
            if ((socket->flags & SOCKET_FLAG_CONNECTED) != 0 &&
                socket->cps.state != CPS_STATE_CONNECTED && !(status & SOCL_STATUS_READABLE)) {
                socket->flags &= ~(SOCKET_FLAG_BOUND | SOCKET_FLAG_CONNECTED);
            }

            if (!(socket->flags & SOCKET_FLAG_BOUND) && !(socket->flags & SOCKET_FLAG_CONNECTED)) {
                status |= SOCL_STATUS_NOT_CONNECTED;
            }
        }
    }
    return status;
}
