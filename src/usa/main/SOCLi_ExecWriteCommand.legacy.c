#include "../game/sockets.h"

/* Copies data into the ring at `offset`, which has room for it, and has the send thread send it.
 * The command goes to the socket that owns the pipe, which need not be `socket`. Returns size, 0
 * when the command could not be queued, or SOCL_ERROR_NO_PACKET. */
int SOCLi_ExecWriteCommand(Socket *socket, char *data, int size, int offset, u16 remotePort,
                           int remoteAddress, int wait) {
    SendPipe *sendPipe = socket->sendPipe;
    CommandPacket *packet;
    int ringSize;
    char *ring;
    unsigned short savedOffset;

    packet = SOCLi_CreateCommandPacket(SOCLi_WriteCallBack, sendPipe->socket, wait);
    if (packet == 0) {
        return SOCL_ERROR_NO_PACKET;
    }
    if ((wait & 1) && socket->type != SOCKET_DATAGRAM) {
        packet->wait = 3;
    } else {
        packet->wait = 0;
    }
    ring = sendPipe->ring.data;
    ringSize = sendPipe->ring.size;
    if (offset + size < ringSize) {
        packet->args.write.first = ring + offset;
        packet->args.write.firstSize = size;
        packet->args.write.second = 0;
        packet->args.write.secondSize = 0;
        offset = offset + size;
    } else {
        packet->args.write.first = ring + offset;
        packet->args.write.firstSize = ringSize - offset;
        packet->args.write.second = ring;
        packet->args.write.secondSize = size - packet->args.write.firstSize;
        offset = packet->args.write.secondSize;
        MI_CpuCopyBytes(data + packet->args.write.firstSize, packet->args.write.second, offset);
    }
    MI_CpuCopyBytes(data, packet->args.write.first, packet->args.write.firstSize);
    savedOffset = sendPipe->writeOffset;
    packet->args.write.endOffset = offset;
    sendPipe->writeOffset = packet->args.write.endOffset;
    if (socket->type == SOCKET_DATAGRAM) {
        if (socket->localPort == 0) {
            socket->localPort = CPS_SocGetEport();
            socket->cps.localPort = socket->localPort;
        }
        packet->args.write.localPort = socket->localPort;
        if (socket->remoteAddress == 0 || remoteAddress != 0) {
            packet->args.write.remoteAddress = remoteAddress;
            packet->args.write.remotePort = remotePort;
        } else {
            packet->args.write.remoteAddress = socket->remoteAddress;
            packet->args.write.remotePort = socket->remotePort;
        }
    } else {
        packet->args.write.remoteAddress = 0;
    }
    if (SOCLi_ExecCommandPacketInSendPipe(sendPipe->socket, packet) != 0) {
        sendPipe->writeOffset = savedOffset;
        size = 0;
    }
    return size;
}
