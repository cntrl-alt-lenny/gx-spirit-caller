extern int func_ov004_021fa81c(void);
extern int func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021eb78c(void);
extern unsigned char data_ov004_02293b94;

void func_ov004_021eb804(void)
{
    if (func_ov004_021fa81c() != 0) {
        return;
    }
    if (data_ov004_02293b94 == 0) {
        func_ov004_021fec44(3, 1, 1, 8);
    }
    func_ov004_021fec44(3, 0, 0x15, 8);
    func_ov004_021e7958(func_ov004_021eb78c);
}
