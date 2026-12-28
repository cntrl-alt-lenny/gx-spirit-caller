#include "ov004_wifi.h"
#include <nitro/os_irq.h>

extern int Mb_RequestChildAction(u32 child, u32 action);
extern void MB_DisconnectChild(u32 child);

void Ov004_BootMbChildren(void) {
    u16 i;
    u16 result = 0;

    for (i = 1; i < 16; i++) {
        int bit = 1 << i;
        if (gOv004_MbWork->status.readyToStart & bit) {
            if (Mb_RequestChildAction(i, 3)) {
                result |= bit;
            } else {
                u16 keep = ~bit;
                int irq = OS_DisableIrq();
                gOv004_MbWork->status.connected &= keep;
                gOv004_MbWork->status.requesting &= keep;
                gOv004_MbWork->status.accepted &= keep;
                gOv004_MbWork->status.downloading &= keep;
                gOv004_MbWork->status.readyToStart &= keep;
                gOv004_MbWork->status.started &= keep;
                OS_RestoreIrq(irq);
                MB_DisconnectChild(i);
            }
        }
    }
    if (result == 0) {
        Ov004_SetMbState(7);
    } else {
        Ov004_SetMbState(4);
    }
}
