/* ip_islocal: non-zero when ip is the broadcast or loopback address, or
 * lies on the same network as gOwnIpAddress under the mask data_0219ee08. */
extern unsigned int data_0219ee08;
extern unsigned int gOwnIpAddress;

int ip_islocal(unsigned int ip) {
    int same = 1;
    if (ip != 0xffffffff && ip != 0x7f000001) {
        if ((ip & data_0219ee08) != (gOwnIpAddress & data_0219ee08)) {
            same = 0;
        }
    }
    return same;
}
