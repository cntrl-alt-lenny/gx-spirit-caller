/* Closes every connection of the socket at once. */
#include "../game/buddy_profiles.h"
#include "../game/peer_socket.h"
#include "../game/datagrams.h"

void Gt2_CloseAllConnections(Gt2Socket *socket) {
    GsHash_VisitItems(socket->connections, Gt2_CloseTableEntry, 0);
}
