#include "../game/network_packets.h"
#include "../game/cps.h"

#define CPS_IP_ADDRESSES_OFFSET 0x0c /* CpsIpHeader.source and destination */

int check_tcpudpsum(void *packet, unsigned int size, unsigned char *header, unsigned int protocol) {
    unsigned int sum;

    sum = calc_checksum_do(packet, size, protocol);
    sum = calc_checksum_do(header + CPS_IP_ADDRESSES_OFFSET, 8, sum);
    sum += size;
    if (sum & 0x10000) {
        sum = (sum + 1) & 0xffff;
    }
    return sum != 0xffff;
}
