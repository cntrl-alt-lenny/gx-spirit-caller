#include "../game/sockets.h"

int SOCLi_ReadAndConsumeBuffer(Socket *socket, int buffer, int size, u16 *remotePort,
                               unsigned int *remoteAddress, int wait, int flags) {
    RecvPipe *recvPipe = socket->recvPipe;
    signed char savedPeek;
    int peek;
    int result;

    peek = (flags & SOCL_READ_PEEK) && (recvPipe != 0);
    if (peek) {
        savedPeek = recvPipe->peek;
        recvPipe->peek = 1;
    }
    if (socket->type == SOCKET_DATAGRAM) {
        result = SOCLi_ReadUdpBuffer(socket, (void *)buffer, size, remotePort, remoteAddress, wait);
    } else {
        result = SOCLi_ReadBuffer(socket, buffer, size, remotePort, remoteAddress, wait);
        if (result >= 0) {
            SOCLi_ConsumeBuffer(socket);
        }
    }
    if (peek) {
        recvPipe->peek = savedPeek;
    }
    return result;
}
