/* func_020341e8 — guarded calls then clear a global */

extern int  func_02034134(void);
extern int  func_02046a74(void);
extern void func_02032638(void);
extern void func_02033814(void);
extern int  data_0219b1fc;

void func_020341e8(void)
{
    if (!func_02034134())
        return;
    if (func_02046a74() > 1) {
        func_02032638();
        func_02033814();
    }
    data_0219b1fc = 0;
}
