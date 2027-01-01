#include "ov004_wifi.h"
#include <nitro/os_irq.h>

/* RECEIVER_... of the console with this number. */
int Ov004_GetMbChildState(int idx) {
    DownloadProgress local;
    int irq = OS_DisableIrq();
    u16 mask = 1 << idx;
    DownloadProgress *s = &gOv004_MbWork->status;

    if (!(s->connected & mask)) {
        OS_RestoreIrq(irq);
        return RECEIVER_NONE;
    }
    MI_CpuCopyBytes(s, &local, sizeof(local));
    OS_RestoreIrq(irq);
    if (local.requesting & mask) {
        return RECEIVER_REQUESTING;
    }
    if (local.accepted & mask) {
        return RECEIVER_ACCEPTED;
    }
    if (local.downloading & mask) {
        return RECEIVER_DOWNLOADING;
    }
    if (local.readyToStart & mask) {
        return RECEIVER_READY;
    }
    return (local.started & mask) ? RECEIVER_STARTED : RECEIVER_CONNECTED;
}
