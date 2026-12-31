#include "../game/sockets.h"

/* Queues data for sending and returns how much. With bit 0 of wait it goes on until all is queued.
 * Otherwise it queues once what fits, or gives SOCL_ERROR_WOULD_BLOCK when there is room for less
 * than `minimum`: all of it or one segment, a datagram always whole. */
int SOCLi_WriteBuffer(Socket *socket, char *data, int size, u16 remotePort, int remoteAddress,
                      int wait) {
    SendPipe *sendPipe = socket->sendPipe;
    Socket *sender = sendPipe->socket;
    int sendBufferSize = sender->cps.sendBuffer.size;
    int count;
    int total = 0;
    int minimum;
    int offset;

    if (socket->type == SOCKET_DATAGRAM) {
        if (size > sendBufferSize - SOCKET_DATAGRAM_HEADER_SIZE) {
            return SOCL_ERROR_TOO_LONG;
        }
        minimum = size;
    } else {
        minimum = sendBufferSize - SOCKET_STREAM_HEADER_SIZE;
        if (size <= minimum) {
            minimum = size;
        }
    }
    while (size > 0) {
        count = SOCLi_AllocWriteBuffer(socket, size, minimum, &offset, wait);
        if (count > 0) {
            if (SOCLi_ExecWriteCommand(socket, data, count, offset, remotePort, remoteAddress,
                                       wait) <= 0) {
                return SOCL_ERROR_WOULD_BLOCK;
            }
            data += count;
            size -= count;
            total += count;
        }
        if (!(wait & 1)) {
            if (count > 0) {
                break;
            }
            return SOCL_ERROR_WOULD_BLOCK;
        }
    }
    return total;
}
