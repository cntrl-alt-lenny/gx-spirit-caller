#include "../game/card_service.h"

#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern void CARD_CheckEnabled(void);
extern int CARDi_TryReadCardDma(CardRomReader *out);
extern void CARD_WaitRomAsync(void *);
extern void CARDi_SetTask(void (*task)(CardService *service));
extern void CARDi_ReadRomSyncCore(CardService *service);

extern int gCartridgeRomOffset;
extern OSThread *gOsThreadInfo[];

void CARDi_ReadRom(unsigned int a, int b, void *c, int d, void (*e)(void *), void *f, int g) {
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
    base->callback = e;
    base->callbackArg = f;
    OS_RestoreIrq(saved);
    base->dma = a;
    base->source = b + gCartridgeRomOffset;
    base->dest = (int)c;
    base->remaining = d;
    if (a <= 3) {
        MI_StopDma(a);
    }
    if (CARDi_TryReadCardDma(request)) {
        if (g) {
            return;
        }
        CARD_WaitRomAsync((void *)g);
        return;
    }
    if (g) {
        CARDi_SetTask(CARDi_ReadRomSyncCore);
        return;
    }
    base->requestThread = gOsThreadInfo[1];
    CARDi_ReadRomSyncCore(base);
}
