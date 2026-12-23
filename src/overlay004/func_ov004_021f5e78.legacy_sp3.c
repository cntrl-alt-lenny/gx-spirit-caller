extern int func_ov004_021fed24(int which);
extern int func_ov004_021f8d70(void);
extern void func_ov004_021feff8(int index);
extern int func_ov004_021e37f0(void);
extern void func_ov004_021ff834(int a, int b);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e78e0(int *a, int *b);
extern void func_ov004_021e7908(int a, int b);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f26e8(void);
extern void func_ov004_021e8f50(void);

void func_ov004_021f5e78(void) {
    int value;

    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (func_ov004_021f8d70() == 0) {
        return;
    }
    func_ov004_021feff8(0);
    func_ov004_021e37f0();
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x15);
    func_ov004_021e7944(2, 1);
    func_ov004_021e78e0(0, &value);
    if (value == 0) {
        func_ov004_021e7908(0, 0);
        func_ov004_021e7958(func_ov004_021f26e8);
    } else {
        func_ov004_021e7958(func_ov004_021e8f50);
    }
}
