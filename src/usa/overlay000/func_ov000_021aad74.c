/* func_ov000_021aad74: Fill32(0, &data_ov000_021c744c, 0x4) — zero a 4-byte slot. */

extern void Fill32(int val, void *dst, int count);
extern char data_ov000_021c744c[];

void func_ov000_021aad74(void) {
    Fill32(0, data_ov000_021c744c, 0x4);
}
