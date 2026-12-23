#include <nitro/os_sync.h>

extern char *data_0219d9f0;

int func_0204320c(void) {
    int value;
    OS_LockMutex(data_0219d9f0 + 0x11dc);
    value = *(int *)(data_0219d9f0 + 0x1000);
    OS_UnlockMutex(data_0219d9f0 + 0x11dc);
    return value;
}
