extern void func_ov004_021e791c(int *first, int *second);
extern void func_ov004_021e36f4(int value);

void func_ov004_021e3a88(int value) {
    int state;

    func_ov004_021e791c(0, &state);
    if (state == 1) {
        func_ov004_021e36f4(value);
    }
}
