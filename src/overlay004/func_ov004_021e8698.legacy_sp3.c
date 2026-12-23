extern void func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021e8614(void);

void func_ov004_021e8698(void) {
    func_ov004_021fec44(3, 1, 0x3f, 0x14);
    func_ov004_021fec44(3, 0, 0x3f, 0x14);
    func_ov004_021e7958(func_ov004_021e8614);
}
