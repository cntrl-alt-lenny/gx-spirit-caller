#include <nitro/os_sync.h>

extern void *data_0219d9d4;

int func_020402ec(void) {
    int result;
    if (data_0219d9d4 == 0) {
        return 0x16;
    }
    OS_LockMutex((char *)data_0219d9d4 + 0x13d8);
    result = *(int *)((char *)data_0219d9d4 + 0x1004);
    OS_UnlockMutex((char *)data_0219d9d4 + 0x13d8);
    return result;
}
