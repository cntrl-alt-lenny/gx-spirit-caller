#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

int udp_read_raw(int *out, void *arg1)
{
    int value;
    int state;
    state = OS_DisableIrq();
    value = *(int *)((char *)arg1 + 0x44);
    while (value == 0) {
        *(int *)((char *)arg1 + 4) = 3;
        OS_SleepThread(0);
        value = *(int *)((char *)arg1 + 0x44);
    }
    OS_RestoreIrq(state);
    *out = value;
    return *(int *)((char *)arg1 + 0x40);
}
