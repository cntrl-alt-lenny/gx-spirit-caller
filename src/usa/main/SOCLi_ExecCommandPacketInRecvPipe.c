#include "../game/sockets.h"

int SOCLi_ExecCommandPacketInRecvPipe(Socket *socket, CommandPacket *packet) {
    return SOCLi_ExecCommandPacket(socket->recvPipe, packet);
}
