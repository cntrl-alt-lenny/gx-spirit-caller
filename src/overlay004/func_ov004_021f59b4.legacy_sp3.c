extern unsigned char data_ov004_02293c08;

extern int func_0203cbc0(void);
extern int func_0203cc58(void);
extern void func_ov004_021e4030(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021efa58(int a);
extern void func_ov004_021f5af8(void);
extern void func_ov004_021f8b84(void);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_02200aac(int a, void *task);

void func_ov004_021f59b4(void *task)
{
    int result = func_0203cc58();
    if (result == 0) {
        return;
    }
    func_ov004_021e4030();
    func_ov004_021f8b84();
    if (result > 0) {
        data_ov004_02293c08 = 1;
        func_ov004_021f8be8(0x11);
    } else {
        func_ov004_021efa58(func_0203cbc0());
        func_ov004_021f8be8(0x12);
    }
    func_ov004_021e7958(func_ov004_021f5af8);
    func_ov004_02200aac(0, task);
}
