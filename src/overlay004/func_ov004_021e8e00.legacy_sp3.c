extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021e8db4(void);
extern void func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021ff890(int a, int b);

void func_ov004_021e8e00(void) {
    func_ov004_021fec44(2, 1, 1, 8);
    func_ov004_021fec44(2, 0, 0x14, 8);
    func_ov004_021ff890(1, 1);
    func_ov004_021ff890(0, 0x14);
    func_ov004_021e7958(func_ov004_021e8db4);
}
