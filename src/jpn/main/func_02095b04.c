/* func_02095b04: increment byte at +0x8 of row in 12-byte-strided array.
 * Uses mla to fuse row-address computation (stride 0xc, not power-of-2).
 */

extern char data_021a8140[];

void func_02095b04(int idx) {
    unsigned char *p = (unsigned char *)(data_021a8140 + idx * 0xc + 0x8);
    *p = (unsigned char)(*p + 1);
}
