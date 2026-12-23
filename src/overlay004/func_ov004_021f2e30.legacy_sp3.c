extern int func_ov004_021ffd70(int mask);
extern void func_ov004_021e3690(int value);
extern int func_ov004_021f3028(void);

void func_ov004_021f2e30(void) {
    if (func_ov004_021ffd70(2)) {
        func_ov004_021e3690(0);
        return;
    }
    if (func_ov004_021f3028()) {
        func_ov004_021e3690(0);
    }
}
