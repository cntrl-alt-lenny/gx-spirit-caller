/* Gt2_UpdateConnections: gives the connections of the socket and the time to
 * Gt2_UpdateOneConnection, one after the other, until one call returns 0. Returns 1 if none did.
 */
#include "../game/buddy_profiles.h"
#include "../game/peer_socket.h"
#include "../game/datagrams.h"

int Gt2_UpdateConnections(Gt2Socket *socket) {
    int now;
    void *result;

    now = Gs_GetMilliseconds();
    result = GsHash_FindByCallback(socket->connections, Gt2_UpdateOneConnection, &now);

    return (result == 0) ? 1 : 0;
}
