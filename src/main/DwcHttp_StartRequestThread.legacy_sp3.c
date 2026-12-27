#include <nitro/os_sync.h>

extern int data_0219d9ec;
extern void DwcHttp_RunRequestThread(char *self);

void DwcHttp_StartRequestThread(void *self, int a1) {
    *(int *)((char *)self + 0x1c0c) = 0;
    OS_InitMutex((char *)self + 0x1bf4);
    OS_InitMutex((char *)self + 0x1a14);
    if (*(int *)((char *)self + 0x1018) == 1) {
        data_0219d9ec = 1;
    } else {
        data_0219d9ec = 0;
    }
    if (*(int *)((char *)self + 0x1ba0) != 0) {
        if (OS_IsThreadTerminated((char *)self + 0x1b34) == 0) {
            return;
        }
    }
    OS_CreateThread((char *)self + 0x1b34, DwcHttp_RunRequestThread, self, (char *)self + 0x1000, 0x1000, a1);
    OS_WakeupThreadDirect((void *)((unsigned int)self + 0x1b34));
}
