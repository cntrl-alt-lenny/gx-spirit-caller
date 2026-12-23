extern unsigned char data_ov004_02293b68;
extern int func_ov004_021fed24(int a);
extern int func_ov004_021e3650(void);
extern void func_ov004_021feff8(int a);
extern int func_ov004_021e37f0(void);
extern void func_ov004_021ff834(int a, int b);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ea344(void);
extern void func_ov004_021e96f8(void);

void func_ov004_021e905c(void) {
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (data_ov004_02293b68 == 0) {
        if (func_ov004_021fed24(1) != 0) {
            return;
        }
    }
    if (func_ov004_021e3650() == 0) {
        return;
    }
    func_ov004_021feff8(0);
    if (data_ov004_02293b68 == 0) {
        func_ov004_021e37f0();
        func_ov004_021ff834(1, 1);
    }
    func_ov004_021ff834(0, 0x15);
    if (data_ov004_02293b68 == 0) {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021ea344);
    } else {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021e96f8);
    }
}
