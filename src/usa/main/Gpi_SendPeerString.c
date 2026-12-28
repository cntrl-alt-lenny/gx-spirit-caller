#include "../game/buddy_service.h"

/* Gpi_SendPeerBytes for a text, without its final zero. */
int Gpi_SendPeerString(GpConnection **connection, GpPeer *peer, const char *text) {
    int length = Runtime_GetStringLength(text);

    return Gpi_SendPeerBytes(connection, peer, text, length);
}
