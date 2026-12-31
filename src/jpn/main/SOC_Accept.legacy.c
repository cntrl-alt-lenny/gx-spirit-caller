#include "../game/socket_service.h"
#include "../game/sockets.h"

/* Returns the new socket; `from` gets the port and address of the other side. */
int SOC_Accept(Socket *socket, SocketAddress *from) {
    u16 port;
    unsigned int address;
    int result = SOCL_Accept(socket, &port, &address);
    if (result >= 0) {
        from->port = SOC_SWAP16(port);
        from->address = SOC_SWAP32(address);
    }
    return result;
}
