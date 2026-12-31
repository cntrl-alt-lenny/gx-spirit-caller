#include "../game/sockets.h"
#include <nitro/os_sync.h>

/* Sets the socket's ports and address; a stream socket then connects. */
int SOCLi_BindCallBack(CommandPacket *packet) {
    Socket *socket = packet->socket;
    RecvPipe *recvPipe = socket->recvPipe;
    int failed = 0;

    OS_LockMutex(&recvPipe->pipe.mutex);
    Cps_SetSocketEndpoints(packet->args.bind.localPort, packet->args.bind.remotePort,
                           packet->args.bind.remoteAddress);
    recvPipe->consumed = 0;

    if (packet->socketType == SOCKET_STREAM || packet->socketType == SOCKET_STREAM_DIRECT) {
        failed = CPS_TcpConnect();
    }
    OS_UnlockMutex(&recvPipe->pipe.mutex);

    if (failed != 0) {
        socket->flags |= SOCKET_FLAG_CONNECT_FAILED;
        return SOCL_ERROR_NETWORK;
    } else {
        socket->flags |= SOCKET_FLAG_CONNECTED;
        return 0;
    }
}
