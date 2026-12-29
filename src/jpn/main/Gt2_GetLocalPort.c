#include "../game/peer_socket.h"
#include "../game/datagrams.h"

unsigned short Gt2_GetLocalPort(void *socket) {
    return ((Gt2Socket *)socket)->port;
}
