#include <nitro/os_sync.h>

extern void *data_0219d8f4;

void DwcAuth_SetStatus(int a) {
    OS_LockMutex((char *)data_0219d8f4 + 0x13d8);
    *(int *)((char *)data_0219d8f4 + 0x1000 + 4) = a;
    OS_UnlockMutex((char *)data_0219d8f4 + 0x13d8);
}
