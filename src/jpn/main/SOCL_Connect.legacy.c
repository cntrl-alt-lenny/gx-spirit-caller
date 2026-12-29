#include "../game/socket_service.h"
#include <game/sockets.h>

extern int gSoclErrorBusy; /* holds SOCL_ERROR_BUSY */

/* Connects a stream socket. A socket that does not block gets SOCL_ERROR_BUSY first; calling again
 * tells how it went. Any other socket only keeps the address for its writes. */
int SOCL_Connect(Socket *socket, u16 port, unsigned int address) {
    int result;

    if (SOCL_SocketIsInvalid((int)socket) != 0 || (socket->flags & SOCKET_FLAG_SHUT_DOWN)) {
        return SOCL_ERROR_INVALID;
    }
    if (!Socket_IsOpen(socket)) {
        return SOCL_ERROR_NOT_OPEN;
    }
    if (Socket_IsStream(socket)) {
        if (socket->flags & SOCKET_FLAG_CONNECTED) {
            return socket->blocking == 1 ? SOCL_ERROR_ALREADY_CONNECTED : 0;
        }
        if (socket->flags & SOCKET_FLAG_BOUND) {
            if (socket->flags & SOCKET_FLAG_CONNECT_FAILED) {
                return socket->result;
            }
            return gSoclErrorBusy;
        }
        socket->remotePort = port;
        socket->remoteAddress = address;
        result = SOCLi_ExecBindCommand(socket);
        if (socket->blocking != 1) {
            result = SOCL_ERROR_BUSY;
        }
        return result;
    }
    socket->remotePort = port;
    socket->remoteAddress = address;
    return 0;
}
