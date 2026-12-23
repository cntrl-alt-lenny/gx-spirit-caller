extern unsigned char data_ov004_02293c18;
extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(void (*func)(void));
extern void func_ov004_021f6a88(void);
extern void func_ov004_021f6b1c(void);
extern void func_ov004_021f6de0(void);
extern void func_ov004_021f8b84(void);
extern void func_ov004_021f8be8(int id);
extern void func_ov004_021f9d40(int value);
extern void func_ov004_021fa898(int a, int b, int c, int d, int e);

void func_ov004_021f6b54(int mode) {
    if (data_ov004_02293c18 != 0) {
        return;
    }
    switch (mode) {
    case 0:
        data_ov004_02293c18 = 3;
        func_ov004_021f8b84();
        func_ov004_021f8be8(0x12);
        func_ov004_021fa898(0x10, 1, 1, -1, 0);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f6b1c);
        break;
    case 1:
        data_ov004_02293c18 = 1;
        func_ov004_021f8b84();
        func_ov004_021e7958(func_ov004_021f6de0);
        break;
    case 2:
        func_ov004_021f8b84();
        func_ov004_021f9d40(0);
        func_ov004_021fa898(0x11, 0, 1, -1, 0);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f6a88);
        break;
    case 3:
        data_ov004_02293c18 = 2;
        func_ov004_021f8b84();
        func_ov004_021f8be8(9);
        func_ov004_021e7958(func_ov004_021f6de0);
        break;
    }
}
