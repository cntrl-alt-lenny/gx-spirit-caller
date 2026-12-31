#include "../game/gs_sockets.h"
#include "../game/sockets.h"

/* The console's own address and the socket's local port; both 0 while there is no address. */
int SOC_GetSockName(int handle, SocketAddress *out) {
    Socket *socket = (Socket *)handle;
    unsigned int address;
    int port;
    int localPort;

    if (socket == 0) {
        return SOCL_ERROR_NOT_OPEN;
    }
    address = SOCL_GetHostID();
    port = socket ? socket->localPort : 0;
    if (address == 0) {
        port = 0;
    }
    localPort = (unsigned short)port;
    out->size = sizeof(SocketAddress);
    out->family = SOCKET_ADDRESS_FAMILY_INET;
    out->port = SOC_SWAP16(localPort);
    out->address = SOC_SWAP32(address);
    return 0;
}
