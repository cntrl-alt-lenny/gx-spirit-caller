#include "../game/socket_service.h"
#include "../game/sockets.h"

/* Starts to close a socket and does not wait for it; SOCL_IsClosed tells when it is done. */
int SOCL_Close(Socket *socket) {
    CommandPacket *packet;

    if ((int)socket <= 0) {
        return SOCL_ERROR_INVALID;
    }
    if (SOCL_SocketIsInTrash((int)socket) != 0) {
        return SOCL_ERROR_BUSY;
    }
    if (SOCL_SocketIsInvalid((int)socket) != 0) {
        return 0;
    }
    if (!Socket_IsOpen(socket)) {
        return SOCL_ERROR_NOT_OPEN;
    }
    if (socket->flags & SOCKET_FLAG_CLOSING) {
        return SOCL_ERROR_BUSY;
    }
    socket->flags |= SOCKET_FLAG_CLOSING | SOCKET_FLAG_SHUT_DOWN;
    if (Socket_IsStream(socket)) {
        /* Ends the send thread; SOCLi_CloseCallBack waits for that. */
        SOCLi_SendCommandPacket(socket->sendPipe, 0);
    }
    packet = SOCLi_CreateCommandPacket(SOCLi_CloseCallBack, socket, 1);
    packet->reply = 0;
    SOCLi_SendCtrlCommandPacket(socket, packet);
    return 0;
}
