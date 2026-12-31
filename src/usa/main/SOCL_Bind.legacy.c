#include "../game/sockets.h"

/* Sets the local port. Only a datagram socket starts to use it at once. */
int SOCL_Bind(Socket *socket, u16 port) {
    if (SOCL_SocketIsInvalid((int)socket) != 0) {
        return SOCL_ERROR_INVALID;
    }
    if (!Socket_IsOpen(socket)) {
        return SOCL_ERROR_NOT_OPEN;
    }
    if (socket->flags & SOCKET_FLAG_BOUND) {
        return SOCL_ERROR_ALREADY_BOUND;
    }
    socket->localPort = port;
    if (socket->type != SOCKET_DATAGRAM) {
        return 0;
    }
    return SOCLi_ExecBindCommand(socket);
}
