/* func_0203a520 - set guard flag, lock, call inner, unlock, clear flag, return inner result */

#include <nitro/os_sync.h>

extern int  data_0219b328;
extern int  data_0219b384;
extern int  func_0203a370(int card, int flags, int player);

int func_0203a520(int a0, int a1)
{
    int r;

    data_0219b328 = 1;
    OS_LockMutex(&data_0219b384);
    r = func_0203a370(a0, a1, 0);
    OS_UnlockMutex(&data_0219b384);
    data_0219b328 = 0;
    return r;
}
