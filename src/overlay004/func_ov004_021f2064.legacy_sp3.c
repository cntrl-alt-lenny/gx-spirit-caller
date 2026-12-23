extern void *func_ov004_021f8b00(void);
extern int func_ov004_021f0bd4(void);
extern int func_ov004_021f13a4(int state);
extern void func_ov004_021f8be8(int code);
extern void func_ov004_021f0754(int state);
extern void func_ov004_021f02b8(void);
extern void func_ov004_021f1ee4(int state);

int func_ov004_021f2064(void)
{
    int state;

    func_ov004_021f8b00();
    state = func_ov004_021f0bd4();
    if (state == 0xe) {
        return 0;
    }
    if (func_ov004_021f13a4(state) == 0) {
        func_ov004_021f8be8(9);
        return 1;
    }
    func_ov004_021f0754(state);
    switch (state) {
    case 2:
    case 3:
    case 7:
    case 8:
        func_ov004_021f02b8();
        break;
    }
    func_ov004_021f1ee4(state);
    return 1;
}
