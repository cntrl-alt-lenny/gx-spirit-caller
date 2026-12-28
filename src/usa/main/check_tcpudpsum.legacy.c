/* check_tcpudpsum: verify a checksum over two spans (one-s complement sum of
 * a0[0..a1) and the 8 bytes at a2 + 0xc, plus a1); non-zero when it is not 0xffff. */
extern unsigned short calc_checksum_do(unsigned char *p, unsigned int n, unsigned int sum);

int check_tcpudpsum(void *packet, unsigned int a1, unsigned char *header, unsigned int initial) {
    unsigned int sum;

    sum = calc_checksum_do(packet, a1, initial);
    sum = calc_checksum_do(header + 0xc, 8, sum);
    sum += a1;
    if (sum & 0x10000) {
        sum = (sum + 1) & 0xffff;
    }
    return sum != 0xffff;
}
