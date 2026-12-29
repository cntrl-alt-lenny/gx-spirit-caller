/* Turns an echo request into its reply and sends it back. When the MAC address is unknown it only
 * asks for it, and no reply goes out. */
#include "../game/network_packets.h"
#include "../game/cps.h"

void reply_icmp(CpsIpHeader *header, CpsIcmpHeader *packet, int length) {
    int target;

    target = get_targetip(Net_Read32(header->source));
    if (target == 0) {
        return;
    }
    if (inq_arpcache(target) == 0) {
        send_arprequest(target);
        return;
    }
    packet->type = ICMP_ECHO_REPLY;
    packet->checksum = 0;
    packet->checksum = Net_Swap16(calc_checksum((u8 *)packet, length));

    send_ip(packet, length, NULL, 0, Net_Read32(header->source), IP_PROTOCOL_ICMP);
}
