/* ip_islocal: non-zero when ip is the broadcast or loopback address, or
 * lies on the same network as gOwnIpAddress under the mask gSubnetMask. */
extern unsigned int gSubnetMask;
extern unsigned int gOwnIpAddress;

int ip_islocal(unsigned int ip) {
    int same = 1;
    if (ip != 0xffffffff && ip != 0x7f000001) {
        if ((ip & gSubnetMask) != (gOwnIpAddress & gSubnetMask)) {
            same = 0;
        }
    }
    return same;
}
