#include "../game/network_packets.h"
#include "../game/cps_addresses.h"
/* ip_islocal: non-zero when ip is the broadcast or loopback address, or
 * lies on the same network as gOwnIpAddress under the mask gSubnetMask. */

int ip_islocal(unsigned int ip) {
    int same = 1;
    if (ip != 0xffffffff && ip != 0x7f000001) {
        if ((ip & gSubnetMask) != (gOwnIpAddress & gSubnetMask)) {
            same = 0;
        }
    }
    return same;
}
