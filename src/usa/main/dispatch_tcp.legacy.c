/* Checks a TCP segment and hands it on by its flags, with the length of its data. SYN together with
 * PSH or URG is ignored. */
#include "../game/cps.h"

extern int check_tcpudpsum(void *packet, unsigned int a1, unsigned char *header, unsigned int initial);
extern void dt_syn(CpsIpHeader *header, CpsTcpHeader *packet, int size);
extern void dt_synack(CpsIpHeader *header, CpsTcpHeader *packet, int size);
extern void dt_ack(CpsIpHeader *header, CpsTcpHeader *packet, unsigned int size);
extern void dt_fin(CpsIpHeader *header, CpsTcpHeader *packet, int size);
extern void dt_rst(CpsIpHeader *header, CpsTcpHeader *packet);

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
