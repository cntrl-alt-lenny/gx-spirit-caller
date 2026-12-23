/* func_ov011_021d10dc: bitfield write — clear bit 7 of row[idx].f_18,
 * OR-in bit 7 from arg1's bit 0 (val & 1) shifted left 7.
 */

extern char data_ov011_021d4580[];

void func_ov011_021d10dc(int idx, unsigned int val) {
    unsigned int *p = (unsigned int *)(data_ov011_021d4580 + idx * 0x28 + 0x18);
    *p = (*p & ~0x80u) | ((val << 31) >> 24);
}
