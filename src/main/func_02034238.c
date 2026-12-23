/* func_02034238 — guarded calls then clear a global */

extern int  func_02034184(void);
extern int  func_02046ae0(void);
extern void func_0203268c(void);
extern void func_02033864(void);
extern int  data_0219b2dc;

void func_02034238(void)
{
    if (!func_02034184())
        return;
    if (func_02046ae0() > 1) {
        func_0203268c();
        func_02033864();
    }
    data_0219b2dc = 0;
}
