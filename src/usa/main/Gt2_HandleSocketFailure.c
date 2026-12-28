#include "../game/datagrams.h"

/* After an error of the socket: closes all connections, tells the game and frees the socket. Only
 * the first error counts. */
void Gt2_HandleSocketFailure(Gt2Socket *socket) {
    if (socket->hasFailed != 0) {
        return;
    }
    socket->hasFailed = 1;
    Gt2_CloseAllConnections(socket);
    if (Gt2_NotifySocketError(socket) == 0) {
        return;
    }
    Gt2_FreeSocket(socket);
}
