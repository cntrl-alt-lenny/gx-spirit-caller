#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

int udp_read_raw(int *out, void *connection) {
    int value;
    int state;

    state = OS_DisableIrq();
    value = *(int *)((char *)connection + 0x44);
    while (value == 0) {
        *(int *)((char *)connection + 4) = 3;
        OS_SleepThread(0);
        value = *(int *)((char *)connection + 0x44);
    }
    OS_RestoreIrq(state);
    *out = value;
    return *(int *)((char *)connection + 0x40);
}
