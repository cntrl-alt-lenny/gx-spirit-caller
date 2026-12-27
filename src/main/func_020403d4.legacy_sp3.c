#include <nitro/os_sync.h>

extern void *data_0219d9d4;
extern void func_02041ea0(int self);

void func_020403d4(void) {
    if (data_0219d9d4 == 0) {
        return;
    }
    OS_LockMutex((char *)data_0219d9d4 + 0x13d8);
    *(int *)((char *)data_0219d9d4 + 0x13f0) = 1;
    OS_UnlockMutex((char *)data_0219d9d4 + 0x13d8);
    if (*(int *)((char *)data_0219d9d4 + 0x1314) != 0) {
        func_02041ea0(*(int *)((char *)data_0219d9d4 + 0x1314));
    }
    if (*(int *)((char *)data_0219d9d4 + 0x1384) != 0) {
        OS_JoinThread((char *)data_0219d9d4 + 0x1318);
    }
}
