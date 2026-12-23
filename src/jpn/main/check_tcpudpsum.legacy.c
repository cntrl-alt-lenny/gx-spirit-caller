/* check_tcpudpsum: verify a checksum over two spans (one-s complement sum of
 * a0[0..a1) and the 8 bytes at a2 + 0xc, plus a1); non-zero when it is not 0xffff. */
extern unsigned int calc_checksum_do(void *p, unsigned int len, unsigned int init);

int check_tcpudpsum(void *a0, unsigned int a1, char *a2, unsigned int a3) {
    unsigned int sum;
    sum = calc_checksum_do(a0, a1, a3);
    sum = calc_checksum_do(a2 + 0xc, 8, sum);
    sum += a1;
    if (sum & 0x10000) {
        sum = (sum + 1) & 0xffff;
    }
    return sum != 0xffff;
}
