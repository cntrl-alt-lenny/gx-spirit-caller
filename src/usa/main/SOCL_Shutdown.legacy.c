#include "../game/socket_service.h"
#include "../game/sockets.h"

/* Marks the socket as shut down: a stream can neither read nor write from here on, even when the
 * result is an error. The end of the connection is queued behind the data still to be sent. */
int SOCL_Shutdown(Socket *socket) {
    SendPipe *sendPipe;
    CommandPacket *packet;

    if (SOCL_SocketIsInvalid((int)socket) != 0) {
        return SOCL_ERROR_INVALID;
    }
    if (!Socket_IsOpen(socket)) {
        return SOCL_ERROR_NOT_OPEN;
    }
    if (!(socket->flags & SOCKET_FLAG_CONNECTED) || (socket->flags & SOCKET_FLAG_SHUT_DOWN)) {
        return SOCL_ERROR_NOT_CONNECTED;
    }
    socket->flags |= SOCKET_FLAG_SHUT_DOWN;
    sendPipe = socket->sendPipe;
    if (sendPipe != 0 && sendPipe->socket != 0) {
        packet = SOCLi_CreateCommandPacket(SOCLi_ShutdownCallBack, sendPipe->socket,
                                           socket->blocking);
        if (packet == 0) {
            return SOCL_ERROR_NO_PACKET;
        }
        return SOCLi_ExecCommandPacketInSendPipe(sendPipe->socket, packet);
    }
    return 0;
}
