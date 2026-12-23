/* func_ov011_021d0f94: bitfield write — clear bits 2..9 of row[idx].f_8
 * and OR-in val's low byte shifted left 2. The trailing `& 0x3fcu` mask
 * is redundant (shifts already isolate the bits) and removing it lets
 * mwcc fuse the lsr into the orr's shifted-operand form.
 */

extern char data_ov011_021d4580[];

void func_ov011_021d0f94(int idx, unsigned int val) {
    unsigned int *p = (unsigned int *)(data_ov011_021d4580 + idx * 0x28 + 0x8);
    *p = (*p & ~0x3fcu) | ((val << 24) >> 22);
}
