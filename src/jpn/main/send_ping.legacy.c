/* Sends one echo request. The identifier is the low half of the running thread's address; the
 * sequence number is also kept in localPort, where process_icmp_reply compares it. */
#include "../game/network_packets.h"
#include "../game/cps.h"

extern u16 gCpsPingSequence; /* the next echo sequence number */

void send_ping(u8 *data, int size, CpsSocket *socket) {
    u8 *frame = socket->sendBuffer;
    CpsIcmpHeader *icmp = (CpsIcmpHeader *)(frame + CPS_TRANSPORT_OFFSET);
    u16 sequence;
    int sum;
    int checksum;
    int high;

    *(u16 *)icmp = ICMP_ECHO_REQUEST; /* type and code */
    icmp->id = (u32)gOsThreadInfo.current;
    icmp->checksum = 0;

    sequence = gCpsPingSequence;
    socket->localPort = sequence;
    gCpsPingSequence = gCpsPingSequence + 1;
    icmp->sequence = sequence;

    sum = calc_checksum_do((u8 *)icmp, sizeof(CpsIcmpHeader), 0);
    sum = calc_checksum_do(data, size, sum);
    checksum = invert_checksum((u16)sum);
    high = checksum >> 8;
    icmp->checksum = high | (checksum << 8);

    send_ip(icmp, sizeof(CpsIcmpHeader), data, size, socket->remoteAddress, IP_PROTOCOL_ICMP);
}
