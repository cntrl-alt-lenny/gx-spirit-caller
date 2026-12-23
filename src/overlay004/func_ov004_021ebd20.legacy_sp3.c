extern unsigned char data_ov004_02293b98;
extern void func_ov004_021e8350(void);
extern void func_ov004_021e3620(void);
extern void func_ov004_021feaa8(int value);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ebc90(void);

void func_ov004_021ebd20(void) {
    if (data_ov004_02293b98 == 0) {
        func_ov004_021e8350();
    }
    func_ov004_021e3620();
    func_ov004_021feaa8(8);
    func_ov004_021e7958(func_ov004_021ebc90);
}
