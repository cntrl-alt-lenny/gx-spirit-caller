/* Builds the reset for a segment on a cleared scratch socket. The socket stays in
 * CPS_STATE_CLOSED, for which send_tcp sends nothing. */
#include <nitro/mi.h>

#include "../game/cps.h"

extern CpsSocket gCpsResetSocket;

void tcp_send_rst(CpsIpHeader *header, CpsTcpHeader *packet, u32 dataLength, int unused) {
    CpsSocket *socket = &gCpsResetSocket;

    MI_CpuFill8(socket, 0, sizeof(CpsSocket));
    socket->localPort = Net_Swap16(packet->destinationPort);
    socket->remotePort = Net_Swap16(packet->sourcePort);
    socket->remoteAddress = Net_Read32(header->source);
    if (packet->flags & TCP_ACK) {
        socket->sendSequence = Net_Read32(packet->ack);
        tcp_send_handshake(socket, TCP_RST, unused);
        return;
    }
    socket->sendSequence = 0;
    socket->receiveSequence = dataLength + Net_Read32(packet->sequence);
    if (packet->flags & (TCP_FIN | TCP_SYN)) {
        socket->receiveSequence += 1;
    }
    tcp_send_handshake(socket, TCP_RST | TCP_ACK, unused);
}
