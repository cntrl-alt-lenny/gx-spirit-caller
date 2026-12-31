#include "../game/sockets.h"

/* Runs in the new socket's own pipe. A stream's send thread gets the same CpsSocket. */
int SOCLi_CreateSocketCallBack(CommandPacket *packet) {
    Socket *socket = packet->socket;
    CPS_SocRegister(&socket->cps);
    signed char type = socket->type;
    SendPipe *sendPipe = socket->sendPipe;
    switch (type) {
        case SOCKET_STREAM:
        case SOCKET_STREAM_DIRECT:
            CPS_SocDup(&sendPipe->pipe.thread);
            CPS_SocUse();
            break;
        case SOCKET_DATAGRAM:
            CPS_SocUse();
            CPS_SocDatagramMode();
            CPS_SetUdpCallback((int)SOCLi_UdpRecvCallback);
            break;
        case SOCKET_DATAGRAM_SENDER:
            CPS_SocDatagramMode();
            break;
        case 3:
            break;
    }
    socket->flags = SOCKET_FLAG_OPEN;
    return 0;
}
