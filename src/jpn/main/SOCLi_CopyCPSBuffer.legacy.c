#include "../game/socket_service.h"
#include <nitro/os_irq.h>

#include "../game/sockets.h"

int SOCLi_CopyCPSBuffer(Socket *socket, int buffer, int size, u16 *remotePort,
    unsigned int *remoteAddress) {
    int available, sourceAddress;
    u16 localPort, sourcePort;
    int saved = OS_DisableIrq();
    const char *data = SOCLi_ReadCPSBuffer(socket, &available, &localPort, &sourcePort,
        &sourceAddress);
    int result;

    if (data != 0) {
        if (available == 0) {
            result = SOCL_ERROR_WOULD_BLOCK;
        } else {
            result = available;
            if (size > available) {
                size = available;
            }
            if (Socket_IsStream(socket)) {
                result = size;
            }
            MI_CpuCopyBytes(data, (void *)buffer, size);
            if (socket->recvPipe->peek == 0) {
                socket->recvPipe->consumed += result;
            }
        }
    } else {
        if (available == 0) {
            result = 0;
        } else {
            result = SOCL_ERROR_INVALID;
        }
        socket->flags &= ~(SOCKET_FLAG_BOUND | SOCKET_FLAG_CONNECTED);
    }
    if (result >= 0) {
        if (remotePort != 0) {
            if (remoteAddress != 0) {
                *remotePort = sourcePort;
                *remoteAddress = sourceAddress;
            }
        }
        if (socket->localPort == 0) {
            socket->localPort = localPort;
        }
    }
    OS_RestoreIrq(saved);
    return result;
}
