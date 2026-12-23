extern unsigned char data_ov004_02293b94;

extern void func_ov004_021eb870(void);
extern void func_ov004_021eb86c(void);
extern int func_ov004_021fa838(void);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021e82e0(int a);
extern void func_ov004_021fa84c(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021eb804(void);

void func_ov004_021eb874(void) {
    func_ov004_021eb870();
    func_ov004_021eb86c();
    switch (func_ov004_021fa838()) {
    case 0:
        data_ov004_02293b94 = 0;
        func_ov004_021f8be8(7);
        break;
    case 1:
        data_ov004_02293b94 = 1;
        func_ov004_021f8be8(0xe);
        break;
    default:
        return;
    }
    func_ov004_021e82e0(0);
    func_ov004_021fa84c();
    func_ov004_021e7958(func_ov004_021eb804);
}
