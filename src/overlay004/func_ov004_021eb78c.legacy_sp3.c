extern int func_ov004_021fed24(int a);
extern int func_ov004_021e82d4(void);
extern int func_ov004_021e8350(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021eb6a4(void);
extern unsigned char data_ov004_02293b90;
extern unsigned char data_ov004_02293b94;

void func_ov004_021eb78c(void)
{
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (data_ov004_02293b90 == 0 && data_ov004_02293b94 == 1) {
        func_ov004_021e82d4();
    } else {
        func_ov004_021e8350();
    }
    func_ov004_021e7958(func_ov004_021eb6a4);
}
