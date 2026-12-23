extern unsigned char data_ov004_02293c0c;
extern void func_ov004_021f601c(void);
extern void func_ov004_021e3a0c(int);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f5fe0(void);

void func_ov004_021f60a0(void) {
    data_ov004_02293c0c = 0;
    func_ov004_021f601c();
    func_ov004_021e3a0c(0x2d);
    func_ov004_021e7958(func_ov004_021f5fe0);
}
