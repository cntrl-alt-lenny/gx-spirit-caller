extern void func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*func)(void));
extern void func_ov004_021f63b8(void);

void func_ov004_021f6438(void)
{
    func_ov004_021fec44(3, 1, 1, 8);
    func_ov004_021fec44(3, 0, 0x15, 8);
    func_ov004_021e7958(func_ov004_021f63b8);
}
