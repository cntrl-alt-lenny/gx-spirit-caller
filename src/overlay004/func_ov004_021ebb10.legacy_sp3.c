extern unsigned char data_ov004_02293b98;
extern int func_ov004_021f8b84(void);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021e82e0(int value);
extern void func_ov004_021ebd20(void);
extern void func_ov004_021e7958(void (*callback)(void));

void func_ov004_021ebb10(int which) {
    func_ov004_021f8b84();
    if (which == 0) {
        data_ov004_02293b98 = 1;
        func_ov004_021f8be8(0x10);
    } else {
        data_ov004_02293b98 = 2;
        func_ov004_021f8be8(0x12);
    }
    func_ov004_021e82e0(0);
    func_ov004_021e7958(func_ov004_021ebd20);
}
