#include "../game/sockets.h"
#include <nitro/os_sync.h>

/* Waits for a connection on the local port and reports who has connected. */
int SOCLi_ListenAcceptCallBack(CommandPacket *packet) {
    Socket *socket = packet->socket;
    RecvPipe *recvPipe = socket->recvPipe;
    u16 remotePort;
    int localAddress;
    int remoteAddress;

    OS_LockMutex(&recvPipe->pipe.mutex);
    Cps_SetSocketEndpoints(packet->args.accept.localPort, 0, 0);
    CPS_TcpListen();
    recvPipe->consumed = 0;
    remoteAddress = CPS_SocWho(&remotePort, &localAddress);
    *packet->args.accept.remotePort = remotePort;
    *packet->args.accept.remoteAddress = remoteAddress;
    socket->flags |= SOCKET_FLAG_CONNECTED;
    OS_UnlockMutex(&recvPipe->pipe.mutex);
    return 0;
}
