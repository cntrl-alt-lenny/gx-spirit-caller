extern int func_ov002_021fd72c(unsigned int packed, int b, int c);

int func_ov002_02259804(int a, unsigned int b) {
    unsigned int packed = (((unsigned int)a << 31) & 0x80000000u) | 0x500000u | (b & 0xffffu);
    return func_ov002_021fd72c(packed, 0, 0);
}
