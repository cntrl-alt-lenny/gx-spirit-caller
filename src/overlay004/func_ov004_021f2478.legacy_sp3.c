extern void *func_ov004_021f8b00(void);
extern void func_ov004_021e78e0(int *out1, int *out2);
extern unsigned short data_ov004_02293bd0;
extern unsigned char data_ov004_02293bc4;
extern unsigned char data_ov004_02293bcc;

void func_ov004_021f2478(void) {
    int value;

    func_ov004_021f8b00();
    func_ov004_021e78e0(0, &value);
    if (value != 0) {
        return;
    }
    data_ov004_02293bd0 = 0;
    data_ov004_02293bc4 = 0;
    data_ov004_02293bcc = 0;
}
