#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

int CPSi_TcpReadRaw(int *out, void *arg1) {
    if (*(int *)((char *)arg1 + 0x44) == 0 && *(unsigned char *)((char *)arg1 + 0x8) == 4) {
        int state = OS_DisableIrq();
        while (*(int *)((char *)arg1 + 0x44) == 0 && *(unsigned char *)((char *)arg1 + 0x8) == 4) {
            *(int *)((char *)arg1 + 4) = 2;
            OS_SleepThread(0);
        }
        OS_RestoreIrq(state);
    } else {
        OS_YieldThread();
    }
    *out = *(int *)((char *)arg1 + 0x44);
    if (*out != 0) {
        return *(int *)((char *)arg1 + 0x40);
    }
    return 0;
}
