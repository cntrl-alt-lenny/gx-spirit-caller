/* func_0200ac28: tail-call Fill32(0, &data_02186978, 0x10). */

extern void Fill32(int val, void *dst, int count);

extern char data_02186978[];

void func_0200ac28(void) {
    Fill32(0, data_02186978, 0x10);
}
