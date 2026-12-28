/* Takes an ICMP packet whose checksum and addresses are right: a reply to our ping, or a request
 * that we answer. */
#include "../game/cps.h"

extern int valid_IP(int source, int destination);
extern void process_icmp_reply(CpsIpHeader *header, CpsIcmpHeader *packet, unsigned int size);
extern void reply_icmp(CpsIpHeader *header, CpsIcmpHeader *packet, int length);

void dispatch_icmp(CpsIpHeader *header, u8 *packet, int size) {
    if (calc_checksum(packet, size) != 0xffff) {
        return;
    }
    if (valid_IP(Net_Read32(header->source), Net_Read32(header->destination)) == 0) {
        return;
    }
    switch (packet[0]) {
    case ICMP_ECHO_REPLY:
        process_icmp_reply(header, (CpsIcmpHeader *)packet, size);
        break;
    case ICMP_ECHO_REQUEST:
        reply_icmp(header, (CpsIcmpHeader *)packet, size);
        break;
    }
}
