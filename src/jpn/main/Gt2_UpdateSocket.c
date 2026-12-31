/* Gt2_UpdateSocket: guarded-call chain — Gt2_ProcessClosedConnections(socket) only if both
 * Gt2_ReceiveDatagrams(socket) and Gt2_UpdateConnections(socket) are non-zero. */
#include "../game/peer_socket.h"
#include "../game/datagrams.h"

void Gt2_UpdateSocket(Gt2Socket *socket) {
    if (!Gt2_ReceiveDatagrams(socket)) {
        return;
    }
    if (!Gt2_UpdateConnections(socket)) {
        return;
    }
    Gt2_ProcessClosedConnections(socket);
}
