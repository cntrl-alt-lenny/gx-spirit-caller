#include "../game/buddy_service.h"

extern char gGpiPeerStateAssertText[], gGpiPeerFileName[];

/* One step of a peer connection: gets it connected, then exchanges messages. */
int Gpi_StepPeer(GpConnection **connection, GpPeer *peer) {
    int result = GP_NO_ERROR;

    if (peer->state == GPI_PEER_NOT_CONNECTED) {
        Assert_Fail(gGpiPeerStateAssertText, gGpiPeerFileName, 0, 0x1d9);
    }
    if (peer->state != PEER_CONNECTED) {
        if (peer->isOutgoing != 0) {
            result = Gpi_UpdatePeerConnection(connection, peer);
        } else {
            result = Gpi_HandlePeerAuth(connection, peer);
        }
    }
    if (result == GP_NO_ERROR && peer->state == PEER_CONNECTED) {
        result = Gpi_ExchangePeerMessages(connection, peer);
    }
    return result;
}
