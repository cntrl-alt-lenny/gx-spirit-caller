#include "../game/peer_socket.h"
#include "../game/datagrams.h"

/* Tries to remove each closed connection of the socket, from the last to the first. */
void Gt2_ProcessClosedConnections(Gt2Socket *socket) {
    int count = DArray_GetCount(socket->closedConnections);
    int i;

    for (i = count - 1; i >= 0; i--) {
        Gt2Connection **item = DArray_GetItem(socket->closedConnections, i);
        Gt2_TryRemoveConnection(*item);
    }
}
