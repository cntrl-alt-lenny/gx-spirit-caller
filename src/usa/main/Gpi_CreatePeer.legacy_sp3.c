#include <runtime/string.h>
#include "../game/buddy_service.h"

/* Frees the text of a GpPeerMessage. */
extern void Gpi_FreePeerMessage(void *item);

/* Adds a peer that is not connected yet to the list. Returns null without memory. */
GpPeer *Gpi_CreatePeer(GpConnection **connection, int profileId, int isOutgoing) {
    GpConnection *c = *connection;
    GpPeer *peer = GsMem_Alloc(sizeof(GpPeer));

    if (peer == 0) {
        return 0;
    }
    memset(peer, 0, sizeof(GpPeer));
    peer->state = GPI_PEER_NOT_CONNECTED;
    peer->isOutgoing = isOutgoing;
    peer->socket = -1;
    peer->profileId = profileId;
    peer->timeout = Gs_GetSeconds(0) + PEER_TIMEOUT_SECONDS;
    peer->next = c->peers;
    peer->messages = DArray_CreateArray(sizeof(GpPeerMessage), 0, Gpi_FreePeerMessage);
    c->peers = peer;
    return peer;
}
