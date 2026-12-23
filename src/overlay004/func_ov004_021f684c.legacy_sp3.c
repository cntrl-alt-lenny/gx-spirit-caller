extern int func_ov004_021fed24(int a);
extern void func_ov004_021e3a88(int a);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f6818(void);

void func_ov004_021f684c(void)
{
    if (func_ov004_021fed24(1))
        return;
    if (func_ov004_021fed24(0))
        return;
    func_ov004_021e3a88(6);
    func_ov004_021e7958(func_ov004_021f6818);
}
