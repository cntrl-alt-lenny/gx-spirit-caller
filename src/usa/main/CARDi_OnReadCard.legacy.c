#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/card_service.h"

extern unsigned int CARDi_ReadRomIDCore(void);
extern void CARDi_CheckPulledOutCore(unsigned int value);
extern void CARDi_SetCardDma(void);

/* Each DMA interrupt completes one block. Wake waiters before calling back on the last one. */
void CARDi_OnReadCard(void) {
    MI_StopDma(gCartridgeState.dma);
    gCartridgeState.source += sizeof(gCardRomReader.cache);
    gCartridgeState.dest += sizeof(gCardRomReader.cache);
    gCartridgeState.remaining -= sizeof(gCardRomReader.cache);
    if (gCartridgeState.remaining == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        {
            CardService *const core = &gCartridgeState;

            void (*callback)(void *);
            void *argument;
            int saved;

            CARDi_CheckPulledOutCore(CARDi_ReadRomIDCore());
            core->request->result = 0;
            callback = core->callback;
            argument = core->callbackArg;
            saved = OS_DisableIrq();
            core->flags &= ~(CARD_FLAG_BUSY | CARD_FLAG_TASK_SET | CARD_FLAG_CANCELLED);
            OS_WakeupThread(&core->busyQueue);
            if (core->flags & 0x10) {
                OS_WakeupThreadDirect(&core->taskThread);
            }
            OS_RestoreIrq(saved);
            if (callback) {
                callback(argument);
            }
        }
    } else {
        CARDi_SetCardDma();
    }
}
