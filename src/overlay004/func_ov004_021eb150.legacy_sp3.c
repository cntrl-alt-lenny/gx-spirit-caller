extern int func_ov004_021fed24(int which);
extern int func_ov004_021e82f8(void);
extern void func_ov004_021e7958(int value);
extern void func_ov004_021eb138(void);

void func_ov004_021eb150(void) {
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (func_ov004_021e82f8() == 0) {
        return;
    }
    func_ov004_021e7958((int)func_ov004_021eb138);
}
