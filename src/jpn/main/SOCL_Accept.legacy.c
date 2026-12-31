#include "../game/sockets.h"

/* Makes a new stream socket on the same local port and waits there for a connection. Returns the
 * new socket. */
int SOCL_Accept(Socket *socket, u16 *remotePort, unsigned int *remoteAddress) {
    if (SOCL_SocketIsInvalid((int)socket) != 0) {
        return SOCL_ERROR_INVALID;
    }
    if (!Socket_IsOpen(socket)) {
        return SOCL_ERROR_NOT_OPEN;
    }
    if (socket->flags & SOCKET_FLAG_BOUND) {
        return SOCL_ERROR_INVALID;
    }
    if (!Socket_IsStream(socket)) {
        return SOCL_ERROR_INVALID;
    }
    if (socket->blocking != 1) {
        return SOCL_ERROR_WOULD_BLOCK;
    }
    int accepted = SOCL_CreateSocket(&gSoclSocketConfig);

    if (accepted < 0) {
        return accepted;
    }
    int result = SOCL_Bind((Socket *)accepted, socket->localPort);

    if (result < 0) {
        return result;
    }
    result = SOCL_ListenAccept((Socket *)accepted, remotePort, remoteAddress);
    if (result < 0) {
        return result;
    }
    return accepted;
}
