#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

/* Frees the text of a GpPeerMessage that leaves GpPeer.messages. */
void Gpi_FreePeerMessage(void *item) {
    GpPeerMessage *message = item;

    GsMem_Free(message->buffer.buffer);
    message->buffer.buffer = 0;
}
