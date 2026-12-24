#include "ov004_wifi.h"
#include <nitro/os_irq.h>

extern int func_020a1b54(u32 x, u32 mode);
extern void MB_DisconnectChild(u32 id);

void Ov004_AcceptMbChild(u16 id) {
    u16 mask;
    int irq;
    if (func_020a1b54(id, 1)) return;
    mask = ~(1 << id);
    irq = OS_DisableIrq();
    gOv004_MbWork->status.connected &= mask;
    gOv004_MbWork->status.requesting &= mask;
    gOv004_MbWork->status.accepted &= mask;
    gOv004_MbWork->status.downloading &= mask;
    gOv004_MbWork->status.readyToStart &= mask;
    gOv004_MbWork->status.started &= mask;
    OS_RestoreIrq(irq);
    MB_DisconnectChild(id);
}
