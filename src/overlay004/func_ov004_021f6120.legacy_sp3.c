extern int func_ov004_021fa81c(void);
extern void func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f60d8(void);

void func_ov004_021f6120(void)
{
    if (func_ov004_021fa81c() != 0) {
        return;
    }
    func_ov004_021fec44(3, 0, 0x14, 8);
    func_ov004_021e7958(func_ov004_021f60d8);
}
