extern int func_ov004_021fed24(int);
extern void func_ov004_02200a3c(int, int);
extern void func_ov004_021fe8bc(int);
extern void func_ov004_021e3ec4(void);
extern void func_ov004_021e3da0(void);
extern void func_ov004_021e7f24(int);
extern void func_ov004_021e7fb4(void);
extern void func_ov004_021f8b14(void);
extern void func_ov004_021e7884(void);
extern int data_ov004_02293b5c;

void func_ov004_021e8614(void)
{
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_02200a3c(0, 0);
    func_ov004_02200a3c(1, 0);
    func_ov004_021fe8bc(1);
    func_ov004_021fe8bc(0);
    func_ov004_021e3ec4();
    func_ov004_021e3da0();
    func_ov004_021e7f24(data_ov004_02293b5c);
    func_ov004_021e7fb4();
    func_ov004_021f8b14();
    func_ov004_021e7884();
}
