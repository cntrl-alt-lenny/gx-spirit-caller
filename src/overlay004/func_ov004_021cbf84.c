/* func_ov004_021cbf84: lay out the b500.9C panel (021ca0a4, slot 1 if active) +
 * the 50x10 frame (021cb778); draw the 36/3 caption (021cb568) when unk90<0.
 * Sibling of 021da898. */
extern void func_ov004_021ca0a4(int a, int b, int c, int d, int e, int f);
extern void func_ov004_021cb778(int a, int b, int c, int d, int e);
extern void func_ov004_021cb568(int a, int b, int c, int d);
extern struct {
    char pad0[0x5f90];
    char cursor[0x38];
} data_ov004_0220b500;

void func_ov004_021cbf84(void) {
    func_ov004_021ca0a4((int)data_ov004_0220b500.cursor, 2, 36, 3, 2,
                        ((*(int *)(((char *)&data_ov004_0220b500) + 0x9C) > 0) ? 1 : 0) + 9);
    func_ov004_021cb778(50, 10, 0, 3, 128);
    if (*(int *)(((char *)&data_ov004_0220b500) + 0x90) >= 0) return;
    func_ov004_021cb568(36, 3, 157, 26);
}
