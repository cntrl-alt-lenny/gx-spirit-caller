extern int func_ov004_021ffd70(int mask);
extern void func_ov004_021e3690(int value);

void func_ov004_021e9248(void)
{
    if (func_ov004_021ffd70(1)) {
        func_ov004_021e3690(1);
    }
    if (func_ov004_021ffd70(2)) {
        func_ov004_021e3690(0);
    }
}
