#include <game/sockets.h>

extern int SOCLi_ReadCallBack(CommandPacket *packet);

int SOCLi_ExecReadCommand(Socket *socket, int buffer, int size, u16 *remotePort,
                          unsigned int *remoteAddress) {
    CommandPacket *packet = SOCLi_CreateCommandPacket(SOCLi_ReadCallBack, socket, 1);

    packet->args.read.buffer = buffer;
    packet->args.read.size = size;
    packet->args.read.remotePort = remotePort;
    packet->args.read.remoteAddress = remoteAddress;
    return SOCLi_ExecCommandPacketInRecvPipe(socket, packet);
}
