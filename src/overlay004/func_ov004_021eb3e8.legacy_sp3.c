extern int func_ov004_021e36b0(void);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021e7958(void (*func)(void));
extern void func_ov004_021eb3c0(void);
extern unsigned char data_ov004_02293b8c;

void func_ov004_021eb3e8(void)
{
    switch (func_ov004_021e36b0()) {
    case 1:
        data_ov004_02293b8c = 1;
        func_ov004_021f8be8(6);
        break;
    case 0:
        data_ov004_02293b8c = 0;
        func_ov004_021f8be8(7);
        break;
    default:
        return;
    }
    func_ov004_021e7958(func_ov004_021eb3c0);
}
