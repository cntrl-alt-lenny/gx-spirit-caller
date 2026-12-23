extern int func_ov004_021e36b0(void);
extern int func_ov004_02200b60(int a, int b, int c, unsigned char d);
extern void func_ov004_021e7958(void (*state)(void));
extern void func_ov004_021ec0a8(void);
extern void func_ov004_021ec31c(void);
extern int data_ov004_02293ba4;

void func_ov004_021ec414(void) {
    if (func_ov004_021e36b0() == -2) {
        return;
    }
    data_ov004_02293ba4 = func_ov004_02200b60(1, (int)func_ov004_021ec0a8, 0, 0x78);
    func_ov004_021e7958(func_ov004_021ec31c);
}
