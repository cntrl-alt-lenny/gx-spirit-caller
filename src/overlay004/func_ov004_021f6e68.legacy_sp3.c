extern int func_ov004_021ffd70(int mask);
extern void func_ov004_021e3690(int value);
extern int func_ov004_021f70cc(void);

void func_ov004_021f6e68(void) {
    if (func_ov004_021ffd70(2)) {
        func_ov004_021e3690(0);
        return;
    }
    if (func_ov004_021f70cc()) {
        func_ov004_021e3690(0);
    }
}
