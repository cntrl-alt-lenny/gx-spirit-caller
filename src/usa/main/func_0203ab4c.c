/* func_0203ab4c - identical wrapper to func_0203a848 around func_0203aa98 */

#include <nitro/os_sync.h>

extern int  data_0219b248;
extern int  data_0219b2a4;
extern int  func_0203aa98(int a0);

void func_0203ab4c(int a0)
{
    data_0219b248 = 1;
    OS_LockMutex(&data_0219b2a4);
    func_0203aa98(a0);
    OS_UnlockMutex(&data_0219b2a4);
    data_0219b248 = 0;
}
