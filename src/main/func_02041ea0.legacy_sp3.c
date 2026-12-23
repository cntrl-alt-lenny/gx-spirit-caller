#include <nitro/os_sync.h>

void func_02041ea0(char *self) {
    if (*(unsigned char *)(self + 0x1000) != 0xff) {
        return;
    }
    OS_LockMutex(self + 0x1bf4);
    *(int *)(self + 0x1c0c) = 1;
    OS_UnlockMutex(self + 0x1bf4);
    if (*(int *)(self + 0x1ba0) != 0) {
        OS_JoinThread(self + 0x1b34);
    }
}
