extern void func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021f28f8(void);
extern void func_ov004_021e7958(void (*callback)(void));

void func_ov004_021f2964(void) {
    func_ov004_021fec44(3, 1, 1, 8);
    func_ov004_021fec44(3, 0, 0x14, 8);
    func_ov004_021e7958(func_ov004_021f28f8);
}
