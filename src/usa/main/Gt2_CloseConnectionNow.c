#include "../game/peer_socket.h"
#include "../game/datagrams.h"

void Gt2_CloseConnectionNow(Gt2Connection *connection) {
    Gt2_CloseConnection(connection, 1);
}
