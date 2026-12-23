extern int func_ov004_021fed24(int which);
extern void func_ov004_021fa898(int a, int b, int c, int d, int e);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f29b0(void);

void func_ov004_021f29e4(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021fa898(0x44, 5, 1, -1, 0);
    func_ov004_021e7958(func_ov004_021f29b0);
}
