/* Broadcasts an ARP request for the address. */
#include <nitro/mi.h>

#include "../game/cps.h"

void send_arprequest(u32 ip) {
    struct {
        CpsEtherHeader ether;
        CpsArpPacket arp;
    } frame;
    u32 own;

    MI_CpuFill8(&frame, 0, sizeof(frame));
    MI_CpuFill8(frame.ether.destination, 0xff, CPS_MAC_SIZE);
    MI_CpuCopyBytes(gOwnMacAddress, frame.ether.source, CPS_MAC_SIZE);
    frame.ether.type = Net_Swap16(ETHER_TYPE_ARP);
    /* one byte each: the frame is already zero */
    ((u8 *)&frame.arp.hardwareType)[1] = 1;
    ((u8 *)&frame.arp.operation)[1] = ARP_REQUEST;
    ((u8 *)&frame.arp.protocolType)[0] = ETHER_TYPE_IP >> 8;
    frame.arp.addressSizes = Net_Swap16(0x604);
    MI_CpuCopyBytes(gOwnMacAddress, frame.arp.senderMac, CPS_MAC_SIZE);
    own = gOwnIpAddress;
    frame.arp.senderIp[0] = Net_Swap16((u16)(own >> 16));
    frame.arp.senderIp[1] = Net_Swap16((u16)own);
    frame.arp.targetIp[0] = Net_Swap16((u16)(ip >> 16));
    frame.arp.targetIp[1] = Net_Swap16((u16)ip);
    send_packet(&frame, sizeof(frame), NULL, 0);
}
