extern int func_ov004_021fed24(int a);
extern void func_ov004_021e5bbc(void);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ee628(void);

void func_ov004_021ee700(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    func_ov004_021e5bbc();
    func_ov004_021f8be8(0x15);
    func_ov004_021e7958(func_ov004_021ee628);
}
