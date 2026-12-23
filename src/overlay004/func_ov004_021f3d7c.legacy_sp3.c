typedef unsigned char u8;

struct Work {
    u8 pad[0xf4];
    u8 unkF4;
};

extern u8 data_ov004_02293be8;

extern int func_ov004_021fed24(int a);
extern int func_ov004_021e3650(void);
extern int func_ov004_021f7d38(void);
extern void func_ov004_021e2ff0(void);
extern void func_ov004_021feff8(int a);
extern void func_ov004_021e37f0(void);
extern void func_ov004_021ff834(int a, int b);
extern void func_ov004_021f7f0c(void);
extern struct Work *func_ov004_021f8b00(void);
extern void func_ov004_021f85c0(int a);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7908(int a, int b);
extern void func_ov004_021e7958(void (*fn)(void));
extern void func_ov004_021f5860(void);
extern void func_ov004_021edf74(void);

void func_ov004_021f3d7c(void)
{
    if (func_ov004_021fed24(1)) {
        return;
    }
    if (func_ov004_021fed24(0)) {
        return;
    }
    if (!func_ov004_021e3650()) {
        return;
    }
    while (!func_ov004_021f7d38()) {
    }
    func_ov004_021e2ff0();
    func_ov004_021feff8(0);
    func_ov004_021e37f0();
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x15);
    if (data_ov004_02293be8 != 1) {
        func_ov004_021f7f0c();
        func_ov004_021f85c0(func_ov004_021f8b00()->unkF4);
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021f5860);
    } else {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7908(0, 0);
        func_ov004_021e7958(func_ov004_021edf74);
    }
}
