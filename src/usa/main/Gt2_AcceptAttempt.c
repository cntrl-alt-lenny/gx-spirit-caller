#include "../game/peer_socket.h"
#include "../game/datagrams.h"

int Gt2_AcceptAttempt(Gt2Connection *connection, Gt2Callbacks *callbacks) {
    return Gt2_AcceptConnection(connection, callbacks);
}
