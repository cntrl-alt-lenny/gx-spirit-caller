extern unsigned char data_ov004_02293bd8;

extern int func_ov004_021fed24(int which);
extern void func_ov004_021e36c4(void);
extern void func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f2c6c(void);

void func_ov004_021f2d4c(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (data_ov004_02293bd8 == 0) {
        func_ov004_021e36c4();
    }
    if (data_ov004_02293bd8 == 0) {
        func_ov004_021fec44(3, 1, 1, 8);
    }
    func_ov004_021fec44(3, 0, 0x15, 8);
    func_ov004_021e7958(func_ov004_021f2c6c);
}
