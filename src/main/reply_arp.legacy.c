/* reply_arp: stamp a size field, relocate a 10-byte chunk, splice
 * in a 6-byte constant, byte-swap gOwnIpAddress's high/low 16-bit
 * halves into two header fields (network byte order), then two more
 * const-splices and a final call -- all addressed relative to `a`,
 * including NEGATIVE offsets (a-8, a-0xe), so `a` sits mid-buffer.
 */

extern void func_02094688(const void *src, void *dst, int n);
extern void send_packet(void *packet, int size, int extra, int extraSize);
extern int gOwnIpAddress;
extern char data_0219ef2c[];

void reply_arp(char *a) {
    unsigned short hi, lo;

    *(unsigned short *)(a + 0x6) = 0x200;
    func_02094688(a + 0x8, a + 0x12, 10);
    func_02094688(data_0219ef2c, a + 0x8, 6);

    hi = (unsigned short)((unsigned int)gOwnIpAddress >> 16);
    hi = (hi >> 8) | (hi << 8);
    *(unsigned short *)(a + 0xe) = hi;

    lo = (unsigned short)gOwnIpAddress;
    lo = (lo >> 8) | (lo << 8);
    *(unsigned short *)(a + 0x10) = lo;

    func_02094688(a + 0x12, a - 0xe, 6);
    func_02094688(data_0219ef2c, a - 0x8, 6);
    send_packet(a - 0xe, 0x2a, 0, 0);
}
