extern void func_ov004_021f7f0c(void);
extern void func_ov004_021e78e0(int *a, int *b);
extern void func_ov004_021f6294(void);
extern void func_ov004_021e3834(int a, int b, int c);
extern void func_ov004_021e3e48(void);
extern void func_ov004_021f84d8(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f6238(void);

void func_ov004_021f6318(void) {
    int state;

    func_ov004_021f7f0c();
    func_ov004_021e78e0(0, &state);
    func_ov004_021f6294();
    func_ov004_021e3834(0x31, -1, 0);
    if (state != 2) {
        func_ov004_021e3e48();
    }
    if (state == 1) {
        func_ov004_021f84d8();
    }
    func_ov004_021e7958(func_ov004_021f6238);
}
