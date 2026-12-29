/* Takes a SYN for a socket: stores the peer and answers with SYN and ACK. */
#include "../game/network_packets.h"
#include <nitro/os_time.h>

#include "../game/cps.h"

void dt_syn_LISTEN(CpsIpHeader *header, CpsTcpHeader *packet, CpsSocket *socket) {
    socket->state = CPS_STATE_SYN_RECEIVED;
    socket->connectTick = OS_GetTick() >> 16;
    socket->localAddress = Net_Read32(header->destination);
    socket->remotePort = Net_Swap16(packet->sourcePort);
    socket->remoteAddress = Net_Read32(header->source);
    socket->receiveSequence = Net_Read32(packet->sequence) + 1;
    parse_mss(packet, socket);
    tcp_send_handshake(socket, TCP_SYN | TCP_ACK, 0);
}
