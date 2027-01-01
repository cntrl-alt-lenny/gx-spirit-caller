#include "game/download_play.h"
#include "ov004_wifi.h"
#include <nitro/os_irq.h>

void Ov004_StartMbDownloads(void) {
    u16 id;
    int irq;

    Ov004_SetMbState(DOWNLOAD_RUNNING);
    for (id = 1; id < 16; id++) {
        if ((gOv004_MbWork->status.connected & (1 << id)) &&
            !(gOv004_MbWork->status.requesting & (1 << id))) {
            if (!(gOv004_MbWork->status.accepted & (1 << id))) {
                u16 mask = ~(1 << id);

                irq = OS_DisableIrq();
                gOv004_MbWork->status.connected &= mask;
                gOv004_MbWork->status.requesting &= mask;
                gOv004_MbWork->status.accepted &= mask;
                gOv004_MbWork->status.downloading &= mask;
                gOv004_MbWork->status.readyToStart &= mask;
                gOv004_MbWork->status.started &= mask;
                OS_RestoreIrq(irq);
                MB_DisconnectChild(id);
            } else {
                Ov004_StartMbDownload(id);
            }
        }
    }
}
