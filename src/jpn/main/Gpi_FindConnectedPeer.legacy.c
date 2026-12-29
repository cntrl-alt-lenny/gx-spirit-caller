#include "../game/buddy_service.h"

GpPeer *Gpi_FindConnectedPeer(GpConnection **connection, int profileId) {
    GpPeer *peer = (*connection)->peers;

    while (peer != 0) {
        if (peer->profileId == profileId && peer->state == PEER_CONNECTED) {
            return peer;
        }
        peer = peer->next;
    }
    return 0;
}
