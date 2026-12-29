#include "../game/peer_socket.h"
#include "../game/datagrams.h"

/* The disposer of a list of connections: frees the one that an item points to. */
void Gt2_FreeConnectionElement(void *item) {
    Gt2_FreeConnection(*(Gt2Connection **)item);
}
