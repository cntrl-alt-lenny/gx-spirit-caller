extern int func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021ff890(int a, int b);
extern void func_ov004_021e7958(void (*cb)(void));
extern void func_ov004_021eb4f4(void);
extern unsigned char data_ov004_02293b88;

void func_ov004_021eb540(void) {
    func_ov004_021fec44(2, 0, 0x15, 8);
    func_ov004_021ff890(0, 0x15);
    if (data_ov004_02293b88 != 0) {
        func_ov004_021fec44(2, 1, 1, 8);
        func_ov004_021ff890(1, 1);
    }
    func_ov004_021e7958(func_ov004_021eb4f4);
}
