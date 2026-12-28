/* Takes one received IPv4 packet; it follows its Ethernet header. A packet whose source is its
 * destination is passed on without the checks. Without an address of our own only UDP is read. */
#include "../game/cps.h"

extern int ip_isme(int address);
extern u8 *check_frag(u8 *packet, int *complete);
extern void dispatch_udp(CpsIpHeader *header, CpsUdpHeader *packet, unsigned int size);
extern void dispatch_icmp(CpsIpHeader *header, u8 *packet, int size);
extern void dispatch_tcp(CpsIpHeader *header, CpsTcpHeader *packet, int size);

void dispatch_ip(u8 *packet, u32 length) {
    int reassembled;
    u8 *whole;
    u32 source, destination;
    int size, protocol;
    u8 *payload;
    u32 headerLength;
    u16 totalLength;

    source = Net_Read32(((CpsIpHeader *)packet)->source);
    destination = Net_Read32(((CpsIpHeader *)packet)->destination);
    if (destination != source) {
        if (!ip_isme(destination)) {
            return;
        }
        if (length < Net_Swap16(((CpsIpHeader *)packet)->totalLength)) {
            return;
        }
        if (calc_checksum(packet, (packet[0] & 15) * 4) != 0xffff) {
            return;
        }
        destination = Net_Read32(((CpsIpHeader *)packet)->destination);
        if (gOwnIpAddress == destination) {
            source = Net_Read32(((CpsIpHeader *)packet)->source);
            reg_arprequest(((CpsEtherHeader *)packet - 1)->source, source, 1);
        }
    }
    whole = check_frag(packet, &reassembled);
    if (!whole) {
        return;
    }
    headerLength = (((CpsIpHeader *)whole)->versionIhl & 15) * 4;
    totalLength = Net_Swap16(((CpsIpHeader *)whole)->totalLength);
    protocol = ((CpsIpHeader *)whole)->protocol;
    payload = whole + headerLength;
    size = totalLength - headerLength;
    if (protocol == IP_PROTOCOL_UDP) {
        dispatch_udp((CpsIpHeader *)whole, (CpsUdpHeader *)payload, size);
    } else if (gOwnIpAddress) {
        if (protocol == IP_PROTOCOL_ICMP) {
            dispatch_icmp((CpsIpHeader *)whole, payload, size);
        } else if (protocol == IP_PROTOCOL_TCP) {
            dispatch_tcp((CpsIpHeader *)whole, (CpsTcpHeader *)payload, size);
        }
    }
    if (reassembled) {
        gCpsFree(whole - sizeof(CpsEtherHeader));
    }
}
