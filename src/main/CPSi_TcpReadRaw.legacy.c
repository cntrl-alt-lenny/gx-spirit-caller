#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

int CPSi_TcpReadRaw(int *out, void *connection) {
    if (*(int *)((char *)connection + 0x44) == 0 && *(unsigned char *)((char *)connection +
        0x8) == 4) {
        int state = OS_DisableIrq();
        while (*(int *)((char *)connection + 0x44) == 0 && *(unsigned char *)((char *)connection +
            0x8) == 4) {
            *(int *)((char *)connection + 4) = 2;
            OS_SleepThread(0);
        }
        OS_RestoreIrq(state);
    } else {
        OS_YieldThread();
    }
    *out = *(int *)((char *)connection + 0x44);
    if (*out != 0) {
        return *(int *)((char *)connection + 0x40);
    }
    return 0;
}
