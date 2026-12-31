#include "../game/sockets.h"
#include <nitro/os_sync.h>

/* Sends the command's part of the ring, then frees it and wakes the writers that wait for room.
 * Returns the bytes sent, or SOCL_ERROR_NETWORK. */
int SOCLi_WriteCallBack(CommandPacket *packet) {
    Socket *socket = packet->socket;
    SendPipe *sendPipe;
    char *buffer;
    int total = 0;
    int capacity;
    int headerSize;
    int count;
    int sent;
    int stream;

    sendPipe = socket->sendPipe;
    stream = (socket->type == SOCKET_STREAM || socket->type == SOCKET_STREAM_DIRECT);
    if (!stream || (socket->flags & SOCKET_FLAG_CONNECTED)) {
        if (packet->args.write.remoteAddress != 0) {
            Cps_SetSocketEndpoints(packet->args.write.localPort, packet->args.write.remotePort,
                                   packet->args.write.remoteAddress);
        }
        headerSize = (socket->type == SOCKET_STREAM || socket->type == SOCKET_STREAM_DIRECT)
                         ? SOCKET_STREAM_HEADER_SIZE
                         : SOCKET_DATAGRAM_HEADER_SIZE;
        buffer = socket->cps.sendBuffer.data + headerSize;
        if (socket->type == SOCKET_STREAM || socket->type == SOCKET_STREAM_DIRECT) {
            capacity = SOCLi_GetOptimumSendBufLen(socket->cps.sendBuffer.size - headerSize);
        } else {
            capacity = socket->cps.sendBuffer.size - headerSize;
        }
        for (;;) {
            count = SOCLi_MemCpy(buffer, capacity, packet);
            if (count <= 0) {
                break;
            }
            sent = (int)CPS_SocWrite((unsigned char *)buffer, count);
            if (sent <= 0) {
                stream = (socket->type == SOCKET_STREAM || socket->type == SOCKET_STREAM_DIRECT);
                if (stream) {
                    socket->flags &=
                        ~(SOCKET_FLAG_BOUND | SOCKET_FLAG_CONNECTED | SOCKET_FLAG_SHUT_DOWN);
                }
                total = SOCL_ERROR_NETWORK;
                break;
            }
            total += sent;
        }
    } else {
        total = SOCL_ERROR_NETWORK;
    }
    sendPipe->readOffset = packet->args.write.endOffset;
    OS_WakeupThread(&sendPipe->writers);
    return total;
}
