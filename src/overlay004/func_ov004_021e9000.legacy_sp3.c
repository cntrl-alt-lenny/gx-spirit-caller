extern signed char func_ov004_021fa838(void);
extern void func_ov004_021f8be8(int msg);
extern void func_ov004_021fa84c(void);
extern void func_ov004_021e7958(void (*func)(void));
extern void func_ov004_021e8fd4(void);
extern unsigned char data_ov004_02293b68;

void func_ov004_021e9000(void) {
    switch (func_ov004_021fa838()) {
    case 1:
        func_ov004_021f8be8(0xe);
        data_ov004_02293b68 = 1;
        break;
    case 0:
        func_ov004_021f8be8(7);
        break;
    default:
        return;
    }
    func_ov004_021fa84c();
    func_ov004_021e7958(func_ov004_021e8fd4);
}
