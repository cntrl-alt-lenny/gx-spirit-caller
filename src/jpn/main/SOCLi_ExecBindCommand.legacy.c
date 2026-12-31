#include "../game/sockets.h"

/* Has the receive thread bind or connect the socket with the ports and address it holds. */
int SOCLi_ExecBindCommand(Socket *socket) {
    CommandPacket *packet = SOCLi_CreateCommandPacket(SOCLi_BindCallBack, socket, socket->blocking);
    if (packet == 0) {
        return SOCL_ERROR_NO_PACKET;
    }
    packet->args.bind.localPort = socket->localPort;
    packet->args.bind.remotePort = socket->remotePort;
    packet->args.bind.remoteAddress = socket->remoteAddress;
    socket->flags |= SOCKET_FLAG_BOUND;
    return SOCLi_ExecCommandPacketInRecvPipe(socket, packet);
}
