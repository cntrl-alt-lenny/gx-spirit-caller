extern int func_ov004_021fed24(int which);
extern void func_ov004_021e3a88(int value);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021e92a8(void);

void func_ov004_021e92dc(void)
{
    if (func_ov004_021fed24(1)) {
        return;
    }
    if (func_ov004_021fed24(0)) {
        return;
    }
    func_ov004_021e3a88(3);
    func_ov004_021e7958(func_ov004_021e92a8);
}
