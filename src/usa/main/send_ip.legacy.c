/* Builds the IPv4 header and sends the payload, in fragments when it is over 0x5c8 bytes. The
 * payload is `length` bytes at `header` followed by `size` bytes at `data`. */
#include "../game/cps.h"

extern u16 gCpsIpPacketId; /* the last IP packet identifier */
extern void send_ip_frag(void *header, u32 prefix, void *data, u32 length, u32 address,
        u32 fragment);

void send_ip(void *header, u32 length, void *data, u32 size, u32 address, u8 protocol) {
    u8 *p = header;
    u16 offset = 0;
    u8 *cursor;
    u16 n;

    ((CpsIpHeader *)p)[-1].versionIhl = 0x45; /* version 4, five words */
    ((CpsIpHeader *)p)[-1].tos = 0;
    gCpsIpPacketId++;
    n = gCpsIpPacketId;
    ((CpsIpHeader *)p)[-1].id = NET_SWAP16(n);
    ((CpsIpHeader *)p)[-1].ttl = 128;
    ((CpsIpHeader *)p)[-1].protocol = protocol;
    n = (u16)(gOwnIpAddress >> 16);
    ((CpsIpHeader *)p)[-1].source[0] = NET_SWAP16(n);
    n = (u16)gOwnIpAddress;
    ((CpsIpHeader *)p)[-1].source[1] = NET_SWAP16(n);
    n = (u16)(address >> 16);
    ((CpsIpHeader *)p)[-1].destination[0] = NET_SWAP16(n);
    n = (u16)address;
    ((CpsIpHeader *)p)[-1].destination[1] = NET_SWAP16(n);
    if (length > CPS_IP_FRAGMENT_SIZE) {
        cursor = p;
        while (length > CPS_IP_FRAGMENT_SIZE) {
            send_ip_frag(p, 0, cursor, CPS_IP_FRAGMENT_SIZE, address, offset | IP_MORE_FRAGMENTS);
            length -= CPS_IP_FRAGMENT_SIZE;
            cursor += CPS_IP_FRAGMENT_SIZE;
            offset += CPS_IP_FRAGMENT_SIZE / 8;
        }
        if (length != 0) {
            if (size != 0) {
                send_ip_frag(p, 0, cursor, length, address, offset | IP_MORE_FRAGMENTS);
            } else {
                send_ip_frag(p, 0, cursor, length, address, offset);
            }
            offset += length >> 3;
            length = 0;
        }
    }
    if (length + size > CPS_IP_FRAGMENT_SIZE) {
        do {
            u32 amount = CPS_IP_FRAGMENT_SIZE - length;

            send_ip_frag(p, length, data, amount, address, offset | IP_MORE_FRAGMENTS);
            size -= amount;
            length = 0;
            data = (u8 *)data + amount;
            offset += CPS_IP_FRAGMENT_SIZE / 8;
        } while (size > CPS_IP_FRAGMENT_SIZE);
    }
    if (length + size == 0) {
        return;
    }
    send_ip_frag(p, length, data, size, address, offset);
}
