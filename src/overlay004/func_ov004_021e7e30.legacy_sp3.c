typedef unsigned char u8;
typedef void (*Proc)(void);

extern u8 data_ov004_02293b30;
extern int data_ov004_02293b34;
extern Proc data_ov004_02293b3c;

extern int func_ov004_021e7dac(int, int);
extern void func_ov004_021e7cdc(void);
extern void func_ov004_021e79c0(void);
extern void func_ov004_021f8c3c(void);
extern void func_ov004_021e7958(Proc);
extern void func_ov004_021e87ac(void);
extern void func_ov004_02200044(void);
extern void func_ov004_02200b7c(int);
extern void func_ov004_021ffa58(void);
extern void func_ov004_0220077c(void);
extern void func_02093820(void);
extern void func_ov004_021e7968(void);

int func_ov004_021e7e30(int a, int b, int c)
{
    int i;

    data_ov004_02293b34 = a;
    if (!func_ov004_021e7dac(b, c)) {
        return -1;
    }
    data_ov004_02293b30 = 0;
    func_ov004_021e7cdc();
    func_ov004_021e79c0();
    func_ov004_021f8c3c();
    func_ov004_021e7958(func_ov004_021e87ac);
    i = 0;
    do {
        func_ov004_02200044();
        data_ov004_02293b3c();
        func_ov004_02200b7c(i);
        func_ov004_021ffa58();
        func_ov004_0220077c();
        func_02093820();
    } while (!data_ov004_02293b30);
    func_ov004_021e7968();
    return 0;
}
