#include <nitro/os_sync.h>

extern char *data_0219d9f0;

void func_02042190(int value) {
    OS_LockMutex(data_0219d9f0 + 0x11dc);
    *(int *)(data_0219d9f0 + 0x1000) = value;
    OS_UnlockMutex(data_0219d9f0 + 0x11dc);
}
