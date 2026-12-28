/* Takes one received ARP packet: gives the sender to the ARP cache, answers a request for our
 * address, and notes a reply that shows another host has our address. */
#include "../game/cps.h"

extern int maccmp(const u16 *left, const u16 *right);
extern void reply_arp(CpsArpPacket *packet);
extern u8 gCpsIpConflict; /* another host answered for our address */

void dispatch_arp(CpsArpPacket *packet, unsigned int size) {
    u16 operation;
    u32 source, destination;
    int fromOurAddress, forUs;

    if (size < sizeof(CpsArpPacket)) {
        return;
    }
    if (maccmp((u16 *)packet->senderMac, (u16 *)gOwnMacAddress) == 0) {
        return;
    }
    if (gOwnIpAddress == 0) {
        return;
    }
    if (packet->hardwareType != Net_Swap16(1)) {
        return;
    }
    if (packet->protocolType != Net_Swap16(ETHER_TYPE_IP)) {
        return;
    }
    if (packet->addressSizes != Net_Swap16(0x604)) {
        return;
    }
    operation = Net_Swap16(packet->operation);
    if (operation != ARP_REQUEST && operation != ARP_REPLY) {
        return;
    }
    source = Net_Read32(packet->senderIp);
    destination = Net_Read32(packet->targetIp);
    fromOurAddress = source == gOwnIpAddress;
    forUs = gOwnIpAddress == destination;
    if (!fromOurAddress) {
        reg_arprequest(packet->senderMac, source, forUs);
    }
    if (operation == ARP_REQUEST && forUs) {
        reply_arp(packet);
        return;
    }
    if (operation == ARP_REPLY && forUs && fromOurAddress) {
        gCpsIpConflict = 1;
    }
}
