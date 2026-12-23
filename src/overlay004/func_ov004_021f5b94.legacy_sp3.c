extern void func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021ff890(int a, int b);
extern void func_ov004_021e78e0(int *out1, int *out2);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f5b50(void);

void func_ov004_021f5b94(void) {
    int value;

    func_ov004_021fec44(2, 0, 0x15, 8);
    func_ov004_021ff890(0, 0x15);
    func_ov004_021e78e0(0, &value);
    if (value == 0) {
        func_ov004_021fec44(2, 1, 1, 8);
        func_ov004_021ff890(1, 1);
    }
    func_ov004_021e7958(func_ov004_021f5b50);
}
