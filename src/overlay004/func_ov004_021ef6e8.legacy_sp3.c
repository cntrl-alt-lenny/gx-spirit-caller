extern int func_ov004_021e72b0(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ef6d0(void);

void func_ov004_021ef6e8(void)
{
    if (func_ov004_021e72b0() == 0x1f) {
        return;
    }
    func_ov004_021e7958(func_ov004_021ef6d0);
}
