/* Builds one TCP segment and sends it; nothing for a closed socket. A SYN segment carries our
 * largest segment size as an option. Advances sendSequence past what was sent. */
#include "../game/cps.h"

extern u8 gCpsTcpipThreadTcpHeader[]; /* where the receive thread builds the TCP header */
extern u16 gCpsMss;        /* the largest segment: told to the peer, and a limit for our own */

void send_tcp(void *data, u32 size, CpsSocket *socket, u32 flags, u32 unused) {
    u8 *p;
    u32 length;
    u16 n;
    int checksum;

    if (socket->state == CPS_STATE_CLOSED) {
        return;
    }
    if (gOsThreadInfo.current == &gCpsTcpipThread) {
        p = gCpsTcpipThreadTcpHeader;
    } else {
        p = socket->sendBuffer + CPS_TRANSPORT_OFFSET;
    }
    if (flags & TCP_SYN) {
        length = sizeof(CpsTcpHeader) + 4;
    } else {
        length = sizeof(CpsTcpHeader);
    }
    n = (u16)(gOwnIpAddress >> 16);
    ((CpsPseudoHeader *)p)[-1].source[0] = NET_SWAP16(n);
    n = (u16)gOwnIpAddress;
    ((CpsPseudoHeader *)p)[-1].source[1] = NET_SWAP16(n);
    n = (u16)(socket->remoteAddress >> 16);
    ((CpsPseudoHeader *)p)[-1].destination[0] = NET_SWAP16(n);
    n = (u16)socket->remoteAddress;
    ((CpsPseudoHeader *)p)[-1].destination[1] = NET_SWAP16(n);
    ((CpsPseudoHeader *)p)[-1].protocol = IP_PROTOCOL_TCP << 8;
    n = length + size;
    ((CpsPseudoHeader *)p)[-1].length = NET_SWAP16(n);
    n = socket->localPort;
    ((CpsTcpHeader *)p)->sourcePort = NET_SWAP16(n);
    n = socket->remotePort;
    ((CpsTcpHeader *)p)->destinationPort = NET_SWAP16(n);
    n = (u16)(socket->sendSequence >> 16);
    ((CpsTcpHeader *)p)->sequence[0] = NET_SWAP16(n);
    n = (u16)socket->sendSequence;
    ((CpsTcpHeader *)p)->sequence[1] = NET_SWAP16(n);
    n = (u16)(socket->receiveSequence >> 16);
    ((CpsTcpHeader *)p)->ack[0] = NET_SWAP16(n);
    n = (u16)socket->receiveSequence;
    ((CpsTcpHeader *)p)->ack[1] = NET_SWAP16(n);
    ((CpsTcpHeader *)p)->dataOffset = (length >> 2) << 4;
    ((CpsTcpHeader *)p)->flags = flags;
    n = socket->receiveCapacity - socket->receiveLength;
    ((CpsTcpHeader *)p)->window = NET_SWAP16(n);
    ((CpsTcpHeader *)p)->checksum = 0;
    ((CpsTcpHeader *)p)->urgent = 0;
    if (flags & TCP_SYN) {
        /* option 2 of length 4: the maximum segment size */
        n = (u16)((gCpsMss + 0x2040000U) >> 16);
        ((u16 *)p)[10] = NET_SWAP16(n);
        n = (u16)(gCpsMss + 0x2040000U);
        ((u16 *)p)[11] = NET_SWAP16(n);
    }
    checksum = calc_checksum_do(p - sizeof(CpsPseudoHeader), length + sizeof(CpsPseudoHeader), 0);
    checksum = calc_checksum_do(data, size, checksum);
    checksum = invert_checksum((u16)checksum);
    ((CpsTcpHeader *)p)->checksum = NET_SWAP16(checksum);
    send_ip(p, length, data, size, socket->remoteAddress, IP_PROTOCOL_TCP);
    socket->sendSequence += size;
    if (flags & (TCP_FIN | TCP_SYN)) {
        ++socket->sendSequence;
    }
}
