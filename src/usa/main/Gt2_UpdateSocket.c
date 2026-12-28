/* Gt2_UpdateSocket: guarded-call chain — Gt2_ProcessClosedConnections(socket) only if both
 * Gt2_ReceiveDatagrams(socket) and Gt2_UpdateConnections(socket) are non-zero. */
#include "../game/datagrams.h"

extern int Gt2_ReceiveDatagrams(Gt2Socket *socket);
extern int Gt2_UpdateConnections(Gt2Socket *socket);
extern void Gt2_ProcessClosedConnections(Gt2Socket *socket);

void Gt2_UpdateSocket(Gt2Socket *socket) {
    if (!Gt2_ReceiveDatagrams(socket)) return;
    if (!Gt2_UpdateConnections(socket)) return;
    Gt2_ProcessClosedConnections(socket);
}
