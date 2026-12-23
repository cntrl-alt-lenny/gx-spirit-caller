/* func_ov002_02259980: pack 3-input (sign-bit + halfword + halfword) +
 * tail-call. Cousin of 02259804 / 02259958 with extra halfword arg.
 */

extern int func_ov002_021e2fc4(unsigned int packed, unsigned int c, int z);

int func_ov002_02259980(int a, unsigned int b, unsigned int c) {
    unsigned int packed = (((unsigned int)a << 31) & 0x80000000u) | 0x4e0000u | (b & 0xffffu);
    return func_ov002_021e2fc4(packed, c & 0xffffu, 0);
}
