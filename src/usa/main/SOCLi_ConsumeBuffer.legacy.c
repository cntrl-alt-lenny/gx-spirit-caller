#include "../game/sockets.h"

/* Has the receive thread remove the bytes already read, once there are enough of them. */
int SOCLi_ConsumeBuffer(Socket *socket) {
    RecvPipe *recvPipe = socket->recvPipe;
    CommandPacket *packet;

    if (recvPipe->consumed < recvPipe->consumeLimit) {
        return 0;
    }
    packet = SOCLi_CreateCommandPacket(SOCLi_ConsumeCallBack, socket, 0);
    if (packet == 0) {
        return SOCL_ERROR_NO_PACKET;
    }
    return SOCLi_ExecCommandPacketInRecvPipe(socket, packet);
}
