/* func_0203ab9c - identical wrapper to func_0203a898 around func_0203aae8 */

#include <nitro/os_sync.h>

extern int  data_0219b328;
extern int  data_0219b384;
extern void func_0203aae8(int a0);

void func_0203ab9c(int a0)
{
    data_0219b328 = 1;
    OS_LockMutex(&data_0219b384);
    func_0203aae8(a0);
    OS_UnlockMutex(&data_0219b384);
    data_0219b328 = 0;
}
