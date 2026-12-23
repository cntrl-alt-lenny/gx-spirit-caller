extern int func_ov004_021fed24(int which);
extern void func_ov004_021e3a88(int arg);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021efc3c(void);

void func_ov004_021efc70(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e3a88(4);
    func_ov004_021e7958(func_ov004_021efc3c);
}
