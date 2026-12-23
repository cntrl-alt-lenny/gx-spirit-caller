extern unsigned char data_ov004_02293b80;
extern void func_ov004_021eaf50(void);
extern void func_ov004_021e3e68(int a);
extern void func_ov004_021e3834(int a, int b, int c);
extern void func_ov004_021e3a0c(int a);
extern void func_ov004_021e7958(void (*cb)(void));
extern void func_ov004_021eaef4(void);

void func_ov004_021eafec(void) {
    data_ov004_02293b80 = 0;
    func_ov004_021eaf50();
    func_ov004_021e3e68(0x13);
    func_ov004_021e3834(0x3c, -1, 0);
    func_ov004_021e3a0c(0x1b);
    func_ov004_021e7958(func_ov004_021eaef4);
}
