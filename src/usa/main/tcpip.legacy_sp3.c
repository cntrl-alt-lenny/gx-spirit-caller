#include "../game/network_packets.h"
#include "../game/cps.h"

extern void *receive_packet(int *out);
extern void dispatch_ip(unsigned char *packet, unsigned int length);

void tcpip(void) {
    unsigned int length[1];
    CpsEtherHeader *packet;
    int raw;
    int ethertype;

    for (;;) {
        packet = receive_packet((int *)length);
        if (length[0] > sizeof(*packet) + sizeof(CpsIpHeader)) {
            raw = packet->type;
            ethertype = Net_Swap16(raw);
            switch (ethertype) {
            case ETHER_TYPE_IP:
                dispatch_ip((unsigned char *)(packet + 1), length[0] - sizeof(*packet));
                break;
            case ETHER_TYPE_ARP:
                dispatch_arp((CpsArpPacket *)(packet + 1), length[0] - sizeof(*packet));
                break;
            }
        }
        throw_packet();
    }
}
