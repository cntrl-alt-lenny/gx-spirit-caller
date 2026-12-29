#include "../game/peer_socket.h"
#include "../game/datagrams.h"

/* Closes the socket's connections, then frees the socket. */
void Gt2_CloseSocket(Gt2Socket *socket) {
    Gt2_CloseAllConnections(socket);
    Gt2_FreeSocket(socket);
}
