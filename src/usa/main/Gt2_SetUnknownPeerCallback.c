#include "../game/datagrams.h"

/* `callback` gets the datagrams from addresses without a connection. */
void Gt2_SetUnknownPeerCallback(Gt2Socket *socket, Gt2UnknownPeerCallback callback) {
    socket->unknownPeer = callback;
}
