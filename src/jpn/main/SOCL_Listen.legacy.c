#include "../game/socket_service.h"
#include "../game/sockets.h"

/* Only checks that SOCL_Accept can use the socket; nothing listens yet. */
int SOCL_Listen(Socket *socket) {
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
    if (socket->blocking == 1) {
        return 0;
    }
    return SOCL_ERROR_WOULD_BLOCK;
}
