/* func_0203a848 - set guard flag, lock, call inner (discard), unlock, clear flag */

extern int  data_0219b248;
extern int  data_0219b2a4;
extern int  func_0203a88c(int a0);
extern void func_020926d0(int *lock);
extern void func_02092660(int *lock);

void func_0203a848(int a0)
{
    data_0219b248 = 1;
    func_020926d0(&data_0219b2a4);
    func_0203a88c(a0);
    func_02092660(&data_0219b2a4);
    data_0219b248 = 0;
}
