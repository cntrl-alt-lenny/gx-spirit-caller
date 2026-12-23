extern unsigned char data_ov004_02293c18;
extern int func_ov004_021fa81c(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021e3638(void);
extern void func_ov004_021f9d40(void (*callback)(void));
extern void func_ov004_021f6b54(void);
extern void func_ov004_021f6de0(void);
extern void func_ov004_021f6eb0(void);

void func_ov004_021f6a10(void) {
    if (func_ov004_021fa81c() != 0) {
        return;
    }
    if (data_ov004_02293c18 == 1) {
        func_ov004_021e7958(func_ov004_021f6de0);
        return;
    }
    func_ov004_021f8be8(0xb);
    func_ov004_021e3638();
    data_ov004_02293c18 = 0;
    func_ov004_021f9d40(func_ov004_021f6b54);
    func_ov004_021e7958(func_ov004_021f6eb0);
}
