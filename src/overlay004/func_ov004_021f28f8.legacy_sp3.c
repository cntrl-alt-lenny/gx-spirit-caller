extern int func_ov004_021fed24(int which);
extern int func_ov004_021e37f0(void);
extern void func_ov004_021ff834(int a, int b);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7958(void (*cb)(void));
extern void func_ov004_021f50b0(void);

void func_ov004_021f28f8(void) {
    if (func_ov004_021fed24(1)) {
        return;
    }
    if (func_ov004_021fed24(0)) {
        return;
    }
    func_ov004_021e37f0();
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x14);
    func_ov004_021e7944(2, 1);
    func_ov004_021e7958(func_ov004_021f50b0);
}
