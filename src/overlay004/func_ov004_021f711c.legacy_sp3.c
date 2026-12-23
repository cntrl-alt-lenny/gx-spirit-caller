extern int func_ov004_02200b60(int a, int b, int c, unsigned char d);
extern void func_ov004_021f70ec(void);
extern int data_ov004_02293c20;

int func_ov004_021f711c(int a) {
    data_ov004_02293c20 = a;
    return func_ov004_02200b60(1, (int)func_ov004_021f70ec, 0, 0x78);
}
