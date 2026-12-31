#include "../game/socket_service.h"
#include "../game/sockets.h"

/* Finds the received bytes that have not been read yet and returns their address, also when there
 * are none but the connection stands (*size 0). Returns 0 when there are none and it does not
 * (*size 0), or when more bytes count as read than are there (*size -1).
 * It uses the CpsSocket that the receive thread has registered. */
const char *SOCLi_ReadCPSBuffer(Socket *socket, int *size, u16 *localPort, u16 *remotePort,
                        int *remoteAddress) {
    RecvPipe *recvPipe = socket->recvPipe;
    CpsSocket *cps = recvPipe->pipe.thread.socket;
    int consumed = recvPipe->consumed;
    int unread = cps->receiveLength - consumed;

    if (unread >= 0) {
        *localPort = cps->localPort;
        *remotePort = cps->remotePort;
        *remoteAddress = cps->remoteAddress;
        *size = unread;
        if (unread == 0 && cps->state != CPS_STATE_CONNECTED) {
            return 0;
        }
    } else {
        *size = -1;
        return 0;
    }
    return cps->recvBuffer.data + consumed;
}
