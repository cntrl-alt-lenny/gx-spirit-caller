#include "../game/buddy_service.h"

extern char gGpiPeerAssertText[], gGpiPeerFileName[], gGpiPeerFalseAssertText[], gGpiRemovePeerNotInListText[];

/* Takes the peer out of the list and frees it. The messages still waiting for it go through the
 * server instead. */
void Gpi_RemovePeer(GpConnection **connection, GpPeer *peer) {
    GpConnection *c = *connection;
    GpPeer *prev;
    GpPeer *cur;
    GpPeerMessage *message;

    if (peer == 0)
        Assert_Fail(gGpiPeerAssertText, gGpiPeerFileName, 0, 0x213);
    prev = c->peers;
    if (prev == peer) {
        c->peers = peer->next;
    } else {
        cur = prev->next;
        while (cur != peer) {
            if (cur == 0) {
                Assert_Fail(gGpiPeerFalseAssertText, gGpiPeerFileName, 0, 0x225);
                Gpi_IgnoreDebugMessage((int)connection, gGpiRemovePeerNotInListText);
                return;
            }
            prev = cur;
            cur = cur->next;
        }
        prev->next = peer->next;
    }
    while (DArray_GetCount(peer->messages) != 0) {
        message = DArray_GetItem(peer->messages, 0);
        if (message->type < BUDDY_MESSAGE_STATUS)
            Gpi_AppendBuddyMessage(connection, peer->profileId, message->type,
                                   message->buffer.buffer + message->textStart);
        DArray_DeleteItem(peer->messages, 0);
    }
    Gpi_FreePeer(connection, peer);
}
