#include "../game/buddy_service.h"

/* Gpi_SendPeerBytes for a text, without its final zero. */
int Gpi_SendPeerString(GpConnection **connection, GpPeer *peer, const char *text) {
    int length = func_020aace8(text);

    return Gpi_SendPeerBytes(connection, peer, text, length);
}
