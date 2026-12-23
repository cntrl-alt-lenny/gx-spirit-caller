extern unsigned char data_ov004_02293c08;

extern char *func_ov004_021f8298(void);
extern int func_0203cb40(void);
extern char *func_02043a6c(void);
extern void func_02094688(const void *src, void *dst, int n);
extern void func_ov004_021e2ff0(void);
extern void func_ov004_021feff8(int index);
extern void func_ov004_021ff834(int a, int b);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f016c(void);
extern void func_ov004_021f60a0(void);

void func_ov004_021f5a2c(void) {
    char *buf = func_ov004_021f8298();

    if (func_0203cb40() == 0) {
        return;
    }
    func_02094688(func_02043a6c(), buf + 0xf0, 0xe);
    func_02094688(func_02043a6c(), buf + 0x1f0, 0xe);
    func_ov004_021e2ff0();
    func_ov004_021feff8(0);
    func_ov004_021ff834(0, 0x15);
    if (data_ov004_02293c08 == 0) {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021f016c);
    } else {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021f60a0);
    }
}
