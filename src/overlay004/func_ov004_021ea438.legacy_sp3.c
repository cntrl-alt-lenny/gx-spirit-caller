extern unsigned char data_ov004_02293b7c;
extern void func_ov004_021e7958(void (*f)(void));
extern void func_ov004_021e82e0(int a);
extern void func_ov004_021e8350(void);
extern void func_ov004_021ea574(void);
extern void func_ov004_021f81a4(void);
extern void func_ov004_021f8b84(void);
extern void func_ov004_021f8be8(int a);

void func_ov004_021ea438(int mode)
{
    if (mode == 2) {
        func_ov004_021f81a4();
        data_ov004_02293b7c = 1;
        func_ov004_021f8b84();
        func_ov004_021f8be8(0x10);
    } else if (mode == 3) {
        data_ov004_02293b7c = 2;
        func_ov004_021f8b84();
        func_ov004_021f8be8(0x12);
    } else {
        data_ov004_02293b7c = 0;
        func_ov004_021f8b84();
        func_ov004_021f8be8(0x12);
    }
    func_ov004_021e82e0(0);
    func_ov004_021e8350();
    func_ov004_021e7958(func_ov004_021ea574);
}
