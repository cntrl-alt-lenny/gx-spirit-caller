extern int func_ov004_021fed24(int arg);
extern void func_ov004_021e82e0(void (*callback)(void));
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ea438(void);
extern void func_ov004_021ea5ac(void);

void func_ov004_021ea5c4(void)
{
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e82e0(func_ov004_021ea438);
    func_ov004_021e7958(func_ov004_021ea5ac);
}
