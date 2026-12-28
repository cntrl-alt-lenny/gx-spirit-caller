#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/card_service.h"

int CARDi_WaitAsync(void) {
    CardService *const p = &gCartridgeState;
    int irq = OS_DisableIrq();
    if (p->flags & CARD_FLAG_BUSY) {
        do {
            OS_SleepThread(&p->busyQueue);
        } while (p->flags & CARD_FLAG_BUSY);
    }
    OS_RestoreIrq(irq);
    if (p->request->result == 0) {
        return 1;
    }
    return 0;
}
