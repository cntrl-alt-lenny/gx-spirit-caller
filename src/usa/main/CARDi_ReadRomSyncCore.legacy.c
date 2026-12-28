#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/card_service.h"
extern int CARDi_ReadFromCache(CardRomReader *request);
extern unsigned int CARDi_ReadRomIDCore(void);
extern void CARDi_CheckPulledOutCore(unsigned int value);

void CARDi_ReadRomSyncCore(CardService *unused) {
    CardRomReader *request = &gCardRomReader;

    if (CARDi_ReadFromCache(request)) {
        request->read(request);
    }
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
        core->flags &= ~0x4c;
        OS_WakeupThread(&core->busyQueue);
        if (core->flags & 0x10) {
            OS_WakeupThreadDirect(&core->taskThread);
        }
        OS_RestoreIrq(saved);
        if (callback) {
            callback(argument);
        }
    }
}
