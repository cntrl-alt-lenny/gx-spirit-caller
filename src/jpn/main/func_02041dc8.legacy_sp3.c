#include <nitro/os_thread.h>
#include <nitro/os_sync.h>

extern void OS_GetLowEntropyData(void *p);
extern void CPS_SslAddRandomSeed(void *a0, int a1);
extern void func_02091680(int delay);

int func_02041dc8(char *self)
{
    if (*(int *)(self + 0x112c) == 1) {
        OS_GetLowEntropyData(self + 0x19d0);
        CPS_SslAddRandomSeed(self + 0x19d0, 0x20);
    }
    OS_LockMutex(self + 0x1bf4);
    if (*(int *)(self + 0x1c0c) == 1) {
        OS_UnlockMutex((OSMutex *)(self + 0x1bf4));
        return 0;
    }
    OS_UnlockMutex((OSMutex *)(self + 0x1bf4));
    func_02091680(0xa);
    return 1;
}


