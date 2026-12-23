/* func_ov011_021d0f10: bitfield RMW into row of 0x28-byte structs. Uses
 * `mla` for the row-address computation. Byte-pointer arithmetic in C
 * source encourages mwcc to fuse mul+add into mla.
 */

extern char data_ov011_021d4580[];

void func_ov011_021d0f10(int idx, unsigned int val) {
    unsigned int *p = (unsigned int *)(data_ov011_021d4580 + idx * 0x28 + 0x8);
    *p = (*p & ~0x3u) | (val & 0x3u);
}
