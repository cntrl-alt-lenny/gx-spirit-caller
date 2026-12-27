/* func_0203a898 - set guard flag, lock, call inner (discard), unlock, clear flag */

#include <nitro/os_sync.h>

extern int  data_0219b328;
extern int  data_0219b384;
extern void func_0203a8dc(int obj);

void func_0203a898(int a0)
{
    data_0219b328 = 1;
    OS_LockMutex(&data_0219b384);
    func_0203a8dc(a0);
    OS_UnlockMutex(&data_0219b384);
    data_0219b328 = 0;
}
