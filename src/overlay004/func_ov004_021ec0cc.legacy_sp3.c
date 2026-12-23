typedef unsigned char u8;

extern u8 data_ov004_02293b9c;
extern void func_ov004_021e2ff0(void);
extern int func_ov004_021e3650(void);
extern int func_ov004_021e37f0(void);
extern void func_ov004_021e7718(int);
extern void func_ov004_021e7944(int, int);
extern void func_ov004_021e7958(void (*)(void));
extern void func_ov004_021ec86c(void);
extern void func_ov004_021f5860(void);
extern u8 func_ov004_021fed24(int);
extern void func_ov004_021feff8(int);
extern void func_ov004_021ff834(int, unsigned int);

void func_ov004_021ec0cc(void) {
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (data_ov004_02293b9c == 0) {
        if (func_ov004_021fed24(1) != 0) {
            return;
        }
    }
    if (func_ov004_021e3650() == 0) {
        return;
    }
    func_ov004_021e7718(data_ov004_02293b9c != 0);
    func_ov004_021e2ff0();
    func_ov004_021feff8(0);
    if (data_ov004_02293b9c == 0) {
        func_ov004_021e37f0();
        func_ov004_021ff834(1, 1);
    }
    func_ov004_021ff834(0, 0x15);
    if (data_ov004_02293b9c == 0) {
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021f5860);
    } else {
        func_ov004_021e7944(0, 0);
        func_ov004_021e7958(func_ov004_021ec86c);
    }
}
