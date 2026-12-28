#include "../game/cps.h"

/* tcpip: packet dispatch loop (never returns) -- poll for the
 * next packet + its length; when long enough, byteswap its ethertype
 * field and route IPv4 (0x800) to dispatch_ip, ARP (0x806) to
 * dispatch_arp, both passed the payload past the 0xe-byte header. */
extern void *receive_packet(int *out);
extern void dispatch_ip(unsigned char *packet, unsigned int length);
extern void dispatch_arp(CpsArpPacket *packet, unsigned int size);
extern void throw_packet(void);

void tcpip(void) {
    unsigned int len[1];
    void *pkt;
    int raw;
    int ethertype;

    for (;;) {
        pkt = receive_packet((int *)len);
        if (len[0] > 0x22) {
            raw = *(unsigned short *)((unsigned char *)pkt + 0xc);
            ethertype = (unsigned short)((raw >> 8) | (raw << 8));
            switch (ethertype) {
            case 0x800:
                dispatch_ip((unsigned char *)pkt + 0xe, len[0] - 0xe);
                break;
            case 0x806:
                dispatch_arp((CpsArpPacket *)((unsigned char *)pkt + 0xe), len[0] - 0xe);
                break;
            }
        }
        throw_packet();
    }
}
