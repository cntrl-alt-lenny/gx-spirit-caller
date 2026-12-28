/* Gt2_UpdateConnections: gives the connections of the socket and the time to
 * Gt2_UpdateOneConnection, one after the other, until one call returns 0. Returns 1 if none did.
 */
#include "../game/datagrams.h"

extern int GsHash_FindByCallback(int a0, void *fn, void *out);

int Gt2_UpdateConnections(Gt2Socket *socket) {
    int now;
    int result;

    now = Gs_GetMilliseconds();
    result = GsHash_FindByCallback((int)socket->connections, (void *)Gt2_UpdateOneConnection, &now);

    return (result == 0) ? 1 : 0;
}
