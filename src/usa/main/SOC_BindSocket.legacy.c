#include "../game/gs_sockets.h"
#include "../game/sockets.h"

/* Uses only the port of `address`. */
int SOC_BindSocket(int socket, SocketAddress *address) {
    int port = address->port;
    return SOCL_Bind((Socket *)socket, SOC_SWAP16(port));
}
