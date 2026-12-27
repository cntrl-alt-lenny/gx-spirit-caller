#include <nitro/os_sync.h>

extern void *data_0219d9d4;
extern void DwcAuth_RunWorker(void);

void func_02040478(void) {
    OS_InitMutex((char *)data_0219d9d4 + 0x13d8);
    *(int *)((char *)data_0219d9d4 + 0x13f0) = 0;
    if (*(int *)((char *)data_0219d9d4 + 0x1384) != 0) {
        if (OS_IsThreadTerminated((char *)data_0219d9d4 + 0x1318) == 0) {
            return;
        }
    }
    OS_CreateThread((char *)data_0219d9d4 + 0x1318, DwcAuth_RunWorker, &data_0219d9d4, (char *)data_0219d9d4 + 0x1000, 0x1000, 0x10);
    OS_WakeupThreadDirect((char *)data_0219d9d4 + 0x1318);
}
