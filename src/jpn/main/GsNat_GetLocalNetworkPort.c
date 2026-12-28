#include "../game/datagrams.h"

/* The port of a socket in network byte order, or 0 if it cannot be found. */
int GsNat_GetLocalNetworkPort(int socket) {
    int length;
    SocketAddress address;

    length = sizeof(address);
    if (Gs_GetSocketAddress(socket, (unsigned char *)&address, &length) == -1) {
        return 0;
    }
    return address.port;
}
