#include "game/download_play.h"
#include "ov004_wifi.h"
#include <nitro/os_irq.h>

void Ov004_BootMbChildren(void) {
    u16 i;
    u16 result = 0;

    for (i = 1; i < 16; i++) {
        int bit = 1 << i;
        if (gOv004_MbWork->status.readyToStart & bit) {
            if (Mb_RequestChildAction(i, MB_ACTION_BOOT)) {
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
        Ov004_SetMbState(DOWNLOAD_FAILED);
    } else {
        Ov004_SetMbState(DOWNLOAD_BOOTING);
    }
}
