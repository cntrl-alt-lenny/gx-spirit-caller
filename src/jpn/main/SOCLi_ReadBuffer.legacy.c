#include "../game/sockets.h"

/* SOCKET_STREAM_DIRECT always reads through the receive thread. Others read from the buffer; when
 * it is empty, bit 0 of wait makes the receive thread wait for data, else SOCL_ERROR_WOULD_BLOCK. */
int SOCLi_ReadBuffer(Socket *socket, int buffer, int size, u16 *remotePort,
                     unsigned int *remoteAddress, int wait) {
    int result;

    if (socket->type == SOCKET_STREAM_DIRECT) {
        return SOCLi_ExecReadCommand(socket, buffer, size, remotePort, remoteAddress);
    }
    result = SOCLi_CopyCPSBuffer(socket, buffer, size, remotePort, remoteAddress);
    if (result != SOCL_ERROR_WOULD_BLOCK) {
        return result;
    }
    if (!(wait & 1)) {
        return result;
    }
    return SOCLi_ExecReadCommand(socket, buffer, size, remotePort, remoteAddress);
}
