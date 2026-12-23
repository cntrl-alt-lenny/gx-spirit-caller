/* func_ov011_021d1104: clone of 021d10dc; clears bit 6 instead of bit 7. */

extern char data_ov011_021d4580[];

void func_ov011_021d1104(int idx, unsigned int val) {
    unsigned int *p = (unsigned int *)(data_ov011_021d4580 + idx * 0x28 + 0x18);
    *p = (*p & ~0x40u) | ((val << 31) >> 25);
}
