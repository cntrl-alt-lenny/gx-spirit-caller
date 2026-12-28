#include "../game/buddy_service.h"

extern char gGpiPeerOutputBufferAssertText[], gGpiBufferFileName[], gGpiPeerLogNamePt[];

/* Sends at once if nothing else is waiting for this peer. Without a send error, what the socket
 * does not take goes to the output buffer. */
int Gpi_SendPeerBytes(GpConnection **connection, GpPeer *peer, const char *data, int size) {
    int total, result, isClosed, bytesSent;

    if (!peer->outputBuffer.buffer) {
        Assert_Fail(gGpiPeerOutputBufferAssertText, gGpiBufferFileName, 0, 0xfb);
    }
    total = 0;
    if (size == 0) {
        return GP_NO_ERROR;
    }
    if (peer->outputBuffer.len - peer->outputBuffer.pos == 0 &&
        DArray_GetCount(peer->messages) == 0) {
        do {
            result = Gpi_SendSocketBytes(connection, peer->socket, data + total, size, &isClosed,
                                         &bytesSent, gGpiPeerLogNamePt);
            if (result != 0) {
                return result;
            }
            if (bytesSent != 0) {
                total += bytesSent;
                size -= bytesSent;
            }
        } while (bytesSent != 0 && size != 0);
    }
    if (size != 0) {
        result = Gpi_AppendBytes(connection, &peer->outputBuffer, data + total, size);
        if (result != 0) {
            return result;
        }
    }
    return GP_NO_ERROR;
}
