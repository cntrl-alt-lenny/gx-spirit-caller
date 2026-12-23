extern int func_ov004_021fed24(int);
extern int func_ov004_021e78b8(void);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7958(void (*fn)(void));
extern void func_ov004_021e8f50(void);
extern void func_ov004_021f50b0(void);

void func_ov004_021e86dc(void)
{
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    switch (func_ov004_021e78b8()) {
    case 0:
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021e8f50);
        break;
    case 1:
        func_ov004_021e7944(1, 1);
        func_ov004_021e7958(func_ov004_021f50b0);
        break;
    }
}
