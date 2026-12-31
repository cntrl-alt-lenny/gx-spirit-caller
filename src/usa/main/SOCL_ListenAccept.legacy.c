#include "../game/sockets.h"

/* Waits until another machine connects to this socket. Only for a blocking stream socket that has
 * a local port and is not connected. */
int SOCL_ListenAccept(Socket *socket, u16 *remotePort, unsigned int *remoteAddress) {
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
    signed char blocking = socket->blocking;
    if (blocking != 1) {
        return SOCL_ERROR_WOULD_BLOCK;
    }
    if (socket->localPort == 0) {
        return SOCL_ERROR_INVALID;
    }
    CommandPacket *packet = SOCLi_CreateCommandPacket(SOCLi_ListenAcceptCallBack, socket, blocking);
    packet->args.accept.localPort = socket->localPort;
    packet->args.accept.remotePort = remotePort;
    packet->args.accept.remoteAddress = remoteAddress;
    socket->flags |= SOCKET_FLAG_BOUND;
    return SOCLi_ExecCommandPacketInRecvPipe(socket, packet);
}
