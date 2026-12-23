extern signed char func_ov004_021e36b0(void);
extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(void (*func)(void));
extern void func_ov004_021f8be8(int value);
extern void func_ov004_021fa898(int a, int b, int c, int d, int e);
extern void func_ov004_021e9000(void);
extern void func_ov004_021e91a4(void);

void func_ov004_021e91cc(void) {
    switch (func_ov004_021e36b0()) {
    case 0:
        func_ov004_021f8be8(7);
        func_ov004_021e7958(func_ov004_021e91a4);
        break;
    case 1:
        func_ov004_021f8be8(6);
        func_ov004_021fa898(0x18, 0, 1, -1, 0);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021e9000);
        break;
    }
}
