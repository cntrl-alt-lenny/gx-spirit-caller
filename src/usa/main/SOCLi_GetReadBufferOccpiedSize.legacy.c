#include "../game/sockets.h"

/* The bytes that a read would find: the first datagram, or the unread data of a stream. */
int SOCLi_GetReadBufferOccpiedSize(Socket *socket) {
    int size;
    RecvPipe *recvPipe;

    recvPipe = socket->recvPipe;
    size = 0;
    if (recvPipe != 0) {
        signed char type = socket->type;
        if (type == SOCKET_DATAGRAM) {
            ReceivedDatagram *datagram = recvPipe->firstDatagram;
            if (datagram != 0) {
                size = datagram->size;
            }
        } else if (type == SOCKET_STREAM || type == SOCKET_STREAM_DIRECT) {
            size = socket->cps.receiveLength - recvPipe->consumed;
        }
    }
    return size;
}
