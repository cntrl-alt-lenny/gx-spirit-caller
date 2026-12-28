#include "../game/buddy_service.h"

extern char gGpiPeerLogNamePr[];

/* Sends the waiting messages of a peer in turn, while nothing else is being sent to it. */
int Gpi_FlushPeerQueue(GpConnection **connection, GpPeer *peer) {
    GpPeerMessage *message;
    int isClosed;
    int result;

    if (peer->outputBuffer.len != 0) {
        return 0;
    }
    while (DArray_GetCount(peer->messages) != 0) {
        message = (GpPeerMessage *)DArray_GetItem(peer->messages, 0);
        result = Gpi_FlushOutputBuffer(connection, peer->socket, &message->buffer, &isClosed, 0,
                                       gGpiPeerLogNamePr);
        if (isClosed != 0 || result != 0) {
            peer->state = PEER_CLOSED;
            return 0;
        }
        if (message->buffer.pos != message->buffer.len) {
            break;
        }
        DArray_DeleteItem(peer->messages, 0);
    }
    return 0;
}
