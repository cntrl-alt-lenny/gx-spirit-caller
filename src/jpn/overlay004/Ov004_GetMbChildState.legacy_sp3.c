#include "ov004_wifi.h"
#include <nitro/os_irq.h>

int Ov004_GetMbChildState(int idx) {
    DownloadProgress local;
    int irq = OS_DisableIrq();
    u16 mask = 1 << idx;
    DownloadProgress *s = &gOv004_MbWork->status;

    if (!(s->connected & mask)) {
        OS_RestoreIrq(irq);
        return 0;
    }
    MI_CpuCopyBytes(s, &local, sizeof(local));
    OS_RestoreIrq(irq);
    if (local.requesting & mask) {
        return 2;
    }
    if (local.accepted & mask) {
        return 3;
    }
    if (local.downloading & mask) {
        return 4;
    }
    if (local.readyToStart & mask) {
        return 5;
    }
    return (local.started & mask) ? 6 : 1;
}
