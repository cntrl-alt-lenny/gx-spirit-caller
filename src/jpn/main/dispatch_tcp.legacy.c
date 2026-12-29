/* Checks a TCP segment and hands it on by its flags, with the length of its data. SYN together with
 * PSH or URG is ignored. */
#include "../game/network_packets.h"
#include "../game/cps.h"

void dispatch_tcp(CpsIpHeader *header, CpsTcpHeader *packet, int size) {
    int flags;

    if (check_tcpudpsum(packet, size, (unsigned char *)header, IP_PROTOCOL_TCP)) {
        return;
    }
    size -= (packet->dataOffset & 0xf0) / 4;
    flags = packet->flags;
    switch (flags & (TCP_ACK | TCP_RST | TCP_SYN | TCP_FIN)) {
    case TCP_SYN:
        if (flags & (TCP_URG | TCP_PSH)) {
            return;
        }
        dt_syn(header, packet, size);
        return;
    case TCP_SYN | TCP_ACK:
        if (flags & (TCP_URG | TCP_PSH)) {
            return;
        }
        dt_synack(header, packet, size);
        return;
    case TCP_ACK:
    case TCP_ACK | TCP_FIN:
        dt_ack(header, packet, size);
        return;
    case TCP_FIN:
        dt_fin(header, packet, size);
        return;
    default:
        if (flags & TCP_RST) {
            dt_rst(header, packet);
            return;
        }
        tcp_send_rst(header, packet, size, 0);
        return;
    }
}
