/* func_0203a4d0 - set guard flag, lock, call inner, unlock, clear flag, return inner result */

#include <nitro/os_sync.h>

extern int  data_0219b248;
extern int  data_0219b2a4;
extern int  func_0203a320(int card, int flags, int player);

int func_0203a4d0(int a0, int a1)
{
    int r;

    data_0219b248 = 1;
    OS_LockMutex(&data_0219b2a4);
    r = func_0203a320(a0, a1, 0);
    OS_UnlockMutex(&data_0219b2a4);
    data_0219b248 = 0;
    return r;
}
