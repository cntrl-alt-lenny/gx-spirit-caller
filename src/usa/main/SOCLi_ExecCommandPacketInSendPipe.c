#include "../game/sockets.h"

int SOCLi_ExecCommandPacketInSendPipe(Socket *socket, CommandPacket *packet) {
    return SOCLi_ExecCommandPacket(socket->sendPipe, packet);
}
