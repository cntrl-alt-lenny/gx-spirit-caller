extern int func_ov004_021fed24(int arg);
extern void func_ov004_021e36c4(void);
extern void func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*func)(void));
extern void func_ov004_021f3d7c(void);

void func_ov004_021f3e60(void)
{
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    func_ov004_021e36c4();
    func_ov004_021fec44(3, 1, 1, 8);
    func_ov004_021fec44(3, 0, 0x15, 8);
    func_ov004_021e7958(func_ov004_021f3d7c);
}
