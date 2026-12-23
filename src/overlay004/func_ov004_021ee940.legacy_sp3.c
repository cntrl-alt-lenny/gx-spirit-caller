extern int func_ov004_021e5ba8(void);
extern void func_ov004_021e7958(int value);
extern void func_ov004_021ee928(void);

void func_ov004_021ee940(void)
{
    if (func_ov004_021e5ba8() == 0xff) {
        return;
    }
    func_ov004_021e7958((int)func_ov004_021ee928);
}
