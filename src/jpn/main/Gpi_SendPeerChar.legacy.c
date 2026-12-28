#include "../game/buddy_service.h"

extern char gGpiPeerOutputBufferAssertText[];
extern char gGpiBufferFileName[];
extern char gGpiPeerLogNamePt[];

/* As Gpi_SendPeerBytes, for one byte: the lowest of `letter`. */
int Gpi_SendPeerChar(GpConnection **connection, GpPeer *peer, int letter) {
    int result;

    if (peer->outputBuffer.buffer == 0) {
        Assert_Fail(gGpiPeerOutputBufferAssertText, gGpiBufferFileName, 0, 0xde);
    }
    if (peer->outputBuffer.len - peer->outputBuffer.pos == 0 &&
        DArray_GetCount(peer->messages) == 0) {
        int isClosed, bytesSent;

        result = Gpi_SendSocketBytes(connection, peer->socket, &letter, 1, &isClosed, &bytesSent,
                                     gGpiPeerLogNamePt);
        if (result != 0) {
            return result;
        }
        if (bytesSent != 0) {
            return GP_NO_ERROR;
        }
    }
    return Gpi_AppendChar(connection, &peer->outputBuffer, *(char *)&letter);
}
