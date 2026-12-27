#include <nitro/os_thread.h>
#include <nitro/os_sync.h>

extern void OS_GetLowEntropyData(void *out);
extern void CPS_SslAddRandomSeed(void *data, int size);
extern void OS_Sleep(int delay);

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
    OS_Sleep(0xa);
    return 1;
}


