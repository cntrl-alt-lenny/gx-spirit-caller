/* func_ov002_021ae52c: pack 2 halfwords + tail-call. */

extern void func_ov002_0229acd0(int kind, int subkind, int p, unsigned int packed);

void func_ov002_021ae52c(int p, unsigned int b, unsigned int c) {
    func_ov002_0229acd0(0x31, 6, p,
        ((unsigned int)(unsigned short)c << 16) | (unsigned int)(unsigned short)b);
}
