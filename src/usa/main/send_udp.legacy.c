/* Sends one UDP datagram from the socket to its remote end. */
#include "../game/network_packets.h"
#include "../game/cps.h"

void send_udp(u8 *data, u32 size, CpsSocket *socket) {
    u8 *frame = socket->sendBuffer;
    u8 *p = frame + CPS_TRANSPORT_OFFSET;
    u16 n;
    int sum;

    n = (u16)(gOwnIpAddress >> 16);
    ((CpsPseudoHeader *)p)[-1].source[0] = NET_SWAP16(n);
    n = (u16)gOwnIpAddress;
    ((CpsPseudoHeader *)p)[-1].source[1] = NET_SWAP16(n);
    n = (u16)(socket->remoteAddress >> 16);
    ((CpsPseudoHeader *)p)[-1].destination[0] = NET_SWAP16(n);
    n = (u16)socket->remoteAddress;
    ((CpsPseudoHeader *)p)[-1].destination[1] = NET_SWAP16(n);
    ((CpsPseudoHeader *)p)[-1].protocol = IP_PROTOCOL_UDP << 8;
    n = size + sizeof(CpsUdpHeader);
    ((CpsUdpHeader *)p)->length = NET_SWAP16(n);
    ((CpsPseudoHeader *)p)[-1].length = ((CpsUdpHeader *)p)->length;
    n = socket->remotePort;
    ((CpsUdpHeader *)p)->destinationPort = NET_SWAP16(n);
    n = socket->localPort;
    ((CpsUdpHeader *)(frame + CPS_TRANSPORT_OFFSET))->sourcePort = NET_SWAP16(n);
    ((CpsUdpHeader *)p)->checksum = 0;
    sum = calc_checksum_do(p - sizeof(CpsPseudoHeader),
        sizeof(CpsPseudoHeader) + sizeof(CpsUdpHeader), 0);
    sum = calc_checksum_do(data, size, sum);
    sum = invert_checksum((u16)sum);
    ((CpsUdpHeader *)p)->checksum = NET_SWAP16(sum);
    send_ip(p, sizeof(CpsUdpHeader), data, size, socket->remoteAddress, IP_PROTOCOL_UDP);
}
