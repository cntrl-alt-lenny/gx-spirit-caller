extern int func_ov004_021e36b0(void);
extern void func_ov004_021e7958(int value);
extern void func_ov004_021e8698(void);
extern void func_ov004_021e8998(void);
extern void func_ov004_021e8b88(void);
extern void func_ov004_021f8be8(int a);

void func_ov004_021e8bb0(void) {
    switch (func_ov004_021e36b0()) {
    case 0:
        func_ov004_021f8be8(7);
        func_ov004_021e7958((int)func_ov004_021e8698);
        break;
    case 1:
        func_ov004_021f8be8(6);
        func_ov004_021e8998();
        func_ov004_021e7958((int)func_ov004_021e8b88);
        break;
    }
}
