/* func_02073df0: non-zero when ip is the broadcast or loopback address, or
 * lies on the same network as data_0219ee3c under the mask data_0219ee08. */
extern unsigned int data_0219ee08;
extern unsigned int data_0219ee3c;

int func_02073df0(unsigned int ip) {
    int same = 1;
    if (ip != 0xffffffff && ip != 0x7f000001) {
        if ((ip & data_0219ee08) != (data_0219ee3c & data_0219ee08)) {
            same = 0;
        }
    }
    return same;
}
