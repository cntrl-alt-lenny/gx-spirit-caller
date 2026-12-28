#include "ov004_wifi.h"
#include <nitro/os_irq.h>

extern int Mb_RequestChildAction(u32 child, u32 action);
extern void MB_DisconnectChild(u32 child);

void Ov004_AcceptMbChild(u16 id) {
    u16 mask;
    int irq;
    if (Mb_RequestChildAction(id, 1)) return;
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
