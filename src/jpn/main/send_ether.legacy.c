/* Builds the Ethernet header before `packet` and sends `headerSize` bytes there followed by `data`.
 * Waits for ARP when the MAC address is unknown, and drops the frame when none comes. */
#include "../game/network_packets.h"
#include "../game/cps.h"

extern void *arprequest(int address); /* asks until answered; NULL when not */

void send_ether(u8 *packet, int headerSize, u8 *data, int size, u32 address, u16 type) {
    u8 *base = packet;
    u8 *mac;

    ((CpsEtherHeader *)base)[-1].type = Net_Swap16(type);

    if (is_multicast(address) == 0) {
        int target = get_targetip(address);

        if (target == 0) {
            return;
        }
        mac = inq_arpcache(target);
        if (mac == NULL) {
            mac = arprequest(target);
        }
        if (mac == NULL) {
            return;
        }
        MI_CpuCopyBytes(mac, ((CpsEtherHeader *)base)[-1].destination, CPS_MAC_SIZE);
    } else {
        ((CpsEtherHeader *)base)[-1].destination[0] = 1;
        ((CpsEtherHeader *)base)[-1].destination[1] = 0;
        ((CpsEtherHeader *)base)[-1].destination[2] = 0x5e;
        ((CpsEtherHeader *)base)[-1].destination[3] = (address >> 16) & 0x7f;
        ((CpsEtherHeader *)base)[-1].destination[4] = address >> 8;
        ((CpsEtherHeader *)base)[-1].destination[5] = address;
    }

    MI_CpuCopyBytes(gOwnMacAddress, ((CpsEtherHeader *)base)[-1].source, CPS_MAC_SIZE);
    send_packet(base - sizeof(CpsEtherHeader), headerSize + sizeof(CpsEtherHeader), data, size);
}
