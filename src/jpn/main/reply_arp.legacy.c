/* Turns a received ARP request into the reply, rebuilds the Ethernet addresses before it and
 * sends the frame. */
#include "../game/cps.h"

void reply_arp(CpsArpPacket *packet) {
    packet->operation = Net_Swap16(ARP_REPLY);
    /* the sender's MAC and IP address become the target's */
    func_02094688(packet->senderMac, packet->targetMac, CPS_MAC_SIZE + 4);
    func_02094688(gOwnMacAddress, packet->senderMac, CPS_MAC_SIZE);

    packet->senderIp[0] = Net_Swap16((u16)(gOwnIpAddress >> 16));
    packet->senderIp[1] = Net_Swap16((u16)gOwnIpAddress);

    func_02094688(packet->targetMac, ((CpsEtherHeader *)packet - 1)->destination, CPS_MAC_SIZE);
    func_02094688(gOwnMacAddress, ((CpsEtherHeader *)packet - 1)->source, CPS_MAC_SIZE);
    send_packet((CpsEtherHeader *)packet - 1,
        sizeof(CpsEtherHeader) + sizeof(CpsArpPacket), NULL, 0);
}
