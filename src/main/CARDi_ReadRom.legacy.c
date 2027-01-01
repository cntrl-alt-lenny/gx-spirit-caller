#include "game/cartridge_state.h"
#include "game/thread_state.h"
#include "game/card_service.h"

#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

/* Reads from the cartridge as soon as no other request runs, by DMA if it can, else in the thread of
 * the card driver. With `async` 0 it returns only when the data is there. */
void CARDi_ReadRom(unsigned int dma, int source, void *dest, int size, void (*callback)(void *),
    void *callbackArg, int async) {
    CardService *const base = &gCartridgeState;
    CardRomReader *request = &gCardRomReader;
    int saved;
    int flags;

    CARD_CheckEnabled();
    saved = OS_DisableIrq();
    flags = base->flags;
    while (flags & 4) {
        OS_SleepThread(&base->busyQueue);
        flags = base->flags;
    }
    base->flags |= 4;
    base->callback = callback;
    base->callbackArg = callbackArg;
    OS_RestoreIrq(saved);
    base->dma = dma;
    base->source = source + gCartridgeRomOffset;
    base->dest = (int)dest;
    base->remaining = size;
    if (dma <= 3) {
        MI_StopDma(dma);
    }
    if (CARDi_TryReadCardDma(request)) {
        if (async) {
            return;
        }
        CARD_WaitRomAsync((void *)async);
        return;
    }
    if (async) {
        CARDi_SetTask(CARDi_ReadRomSyncCore);
        return;
    }
    base->requestThread = gOsThreadInfo.current;
    CARDi_ReadRomSyncCore(base);
}
