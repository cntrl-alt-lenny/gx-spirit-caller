/* func_ov011_021d0b58: Fill32(0, &data_ov011_021d4580, 0x1a0) — zero a 416-byte slot. */

extern void Fill32(int val, void *dst, int count);
extern char data_ov011_021d4580[];

void func_ov011_021d0b58(void) {
    Fill32(0, data_ov011_021d4580, 0x1a0);
}
