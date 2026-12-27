/* func_0203a848 - set guard flag, lock, call inner (discard), unlock, clear flag */

#include <nitro/os_sync.h>

extern int  data_0219b248;
extern int  data_0219b2a4;
extern void func_0203a88c(int obj);

void func_0203a848(int a0)
{
    data_0219b248 = 1;
    OS_LockMutex(&data_0219b2a4);
    func_0203a88c(a0);
    OS_UnlockMutex(&data_0219b2a4);
    data_0219b248 = 0;
}
