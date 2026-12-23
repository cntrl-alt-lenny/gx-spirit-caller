extern int func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021e86dc(void);

void func_ov004_021e8768(void) {
    func_ov004_021fec44(2, 1, 2, 0x14);
    func_ov004_021fec44(2, 0, 2, 0x14);
    func_ov004_021e7958(func_ov004_021e86dc);
}
