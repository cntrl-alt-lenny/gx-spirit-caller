#include "../game/sockets.h"

/* One byte of the ring always stays free, so that equal offsets mean empty. */
int SOCLi_GetWriteBufferFreeSize(Socket *socket) {
    SendPipe *sendPipe = socket->sendPipe;
    int ringSize = sendPipe->ring.size;
    int result = sendPipe->writeOffset;

    result = sendPipe->readOffset - result;
    result--;
    if (result < 0) {
        result += ringSize;
    }
    return result;
}
