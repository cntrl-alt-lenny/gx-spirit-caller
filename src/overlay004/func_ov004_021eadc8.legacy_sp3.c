extern int func_ov004_021e36b0(void);
extern void func_ov004_021f8be8(int);
extern void func_ov004_021e7958(void (*)(void));
extern void func_ov004_021eada0(void);
extern unsigned char data_ov004_02293b80;

void func_ov004_021eadc8(void)
{
    switch (func_ov004_021e36b0()) {
    case 0:
        func_ov004_021f8be8(7);
        break;
    case 1:
        func_ov004_021f8be8(6);
        data_ov004_02293b80 = 1;
        break;
    default:
        return;
    }
    func_ov004_021e7958(func_ov004_021eada0);
}
