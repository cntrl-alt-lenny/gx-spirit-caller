extern unsigned char data_ov004_02293c18;
extern int func_ov004_021fed24(int screen);
extern int func_ov004_021e3650(void);
extern void func_ov004_021f9d58(void);
extern void func_ov004_021e2ff0(void);
extern void func_ov004_021feff8(int a);
extern void func_ov004_021e37f0(void);
extern void func_ov004_021ff834(int screen, int planes);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f50b0(void);
extern void func_ov004_021f69b8(void);
extern void func_ov004_021f65a0(void);

void func_ov004_021f6c58(void)
{
    if (func_ov004_021fed24(0))
        return;
    if (data_ov004_02293c18 == 2) {
        if (func_ov004_021fed24(1))
            return;
    }
    if (!func_ov004_021e3650())
        return;
    func_ov004_021f9d58();
    func_ov004_021e2ff0();
    func_ov004_021feff8(0);
    if (data_ov004_02293c18 == 2 || data_ov004_02293c18 == 3) {
        func_ov004_021e37f0();
        func_ov004_021ff834(1, 1);
    }
    func_ov004_021ff834(0, 0x15);
    if (data_ov004_02293c18 == 2) {
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021f50b0);
    } else if (data_ov004_02293c18 == 3) {
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021f69b8);
    } else {
        func_ov004_021e7944(0, 0);
        func_ov004_021e7958(func_ov004_021f65a0);
    }
}
