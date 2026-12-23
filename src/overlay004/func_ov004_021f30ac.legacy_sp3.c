extern unsigned char data_ov004_02293bdc;

extern int func_ov004_021e84c0(void);
extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(void (*task)(void));
extern void func_ov004_021e8494(void);
extern void func_ov004_021f3074(void);
extern void func_ov004_021f32dc(void);
extern void func_ov004_021f8b84(void);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021fa898(int a, int b, int c, int d, int e);

void func_ov004_021f30ac(void)
{
    switch (func_ov004_021e84c0()) {
    case 3:
        data_ov004_02293bdc = 1;
        func_ov004_021f8b84();
        func_ov004_021e8494();
        func_ov004_021e7958(func_ov004_021f32dc);
        break;
    case 4:
        data_ov004_02293bdc = 0;
        func_ov004_021f8b84();
        func_ov004_021f8be8(9);
        func_ov004_021fa898(0xd, 1, 1, -1, 0);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f3074);
        break;
    case 5:
        data_ov004_02293bdc = 0;
        func_ov004_021f8b84();
        func_ov004_021f8be8(0x12);
        func_ov004_021fa898(0xe, 1, 1, -1, 0);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f3074);
        break;
    }
}
