/* func_ov004_021da898: lay out the b500.9C panel (021ca0a4) + the 50x10 frame
 * (021da100); when unk90 is unset (<0) also draw the 36/3 caption (021d9ef0). */
extern void func_ov004_021ca0a4(int a, int b, int c, int d, int e, int f);
extern void func_ov004_021da100(int a, int b, int c, int d, int e);
extern void func_ov004_021d9ef0(int a, int b, int c, int d);
typedef struct {
    char pad0[0x90];
    int unk90;
    char pad94[0x8];
    int unk9c;
    char pada0[0x5ef0];
    char cursor[0x38];
} State;
extern State data_ov004_0220b500;

void func_ov004_021da898(void) {
    State *b = &data_ov004_0220b500;
    func_ov004_021ca0a4((int)data_ov004_0220b500.cursor, 2, 36, 3, 2, b->unk9c + 9);
    func_ov004_021da100(50, 10, 0, 3, 128);
    if (b->unk90 >= 0) return;
    func_ov004_021d9ef0(36, 3, 157, 26);
}
