extern unsigned char data_ov004_02293be4;
extern int func_ov004_021e84c0(void);
extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f37f0(void);
extern void func_ov004_021f3a1c(void);
extern void func_ov004_021f8b84(void);
extern void func_ov004_021f8be8(int code);
extern void func_ov004_021fa898(int a, int b, int c, int d, int e);

void func_ov004_021f3828(void) {
    switch (func_ov004_021e84c0()) {
    case 1:
        data_ov004_02293be4 = 1;
        func_ov004_021e7958(func_ov004_021f3a1c);
        break;
    case 4:
        data_ov004_02293be4 = 0;
        func_ov004_021f8b84();
        func_ov004_021f8be8(9);
        func_ov004_021fa898(0xd, 1, 1, -1, 0);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f37f0);
        break;
    }
}
