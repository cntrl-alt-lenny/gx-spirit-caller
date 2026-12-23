extern int func_ov004_021e78b8(void);
extern void func_ov004_021e78e0(int *out1, int *out2);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021e8698(void);
extern void func_ov004_021f5f34(void);
extern unsigned char data_ov004_02293c0c;

void func_ov004_021f5df8(void) {
    int value;

    data_ov004_02293c0c++;
    if (data_ov004_02293c0c < 0xb4) {
        return;
    }
    func_ov004_021e78e0(0, &value);
    switch (func_ov004_021e78b8()) {
    case 0:
        break;
    case 1:
        if (value != 0) {
            func_ov004_021e7958(func_ov004_021e8698);
            return;
        }
        break;
    }
    func_ov004_021e7958(func_ov004_021f5f34);
}
