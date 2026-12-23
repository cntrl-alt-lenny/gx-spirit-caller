extern int func_ov004_021fed24(int a);
extern int func_ov004_021e3650(void);
extern void func_ov004_021feff8(int a);
extern void func_ov004_021e37f0(void);
extern void func_ov004_021ff834(int a, int b);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7958(void (*fn)(void));
extern void func_ov004_021ea344(void);

void func_ov004_021e9724(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (func_ov004_021e3650() == 0) {
        return;
    }
    func_ov004_021feff8(0);
    func_ov004_021e37f0();
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x15);
    func_ov004_021e7944(0, 1);
    func_ov004_021e7958(func_ov004_021ea344);
}
