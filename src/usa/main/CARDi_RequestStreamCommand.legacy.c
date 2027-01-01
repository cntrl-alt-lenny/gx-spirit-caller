#include "../game/cps.h"
#include "../game/card_service.h"

#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern void BuildInfo_IgnoreLibraryTag(void *unused);

int CARDi_RequestStreamCommand(unsigned int src, unsigned int dst, unsigned int length,
    void (*callback)(void *), void *arg, int async, int type, int retry, int mode) {
    CardService *const service = &gCartridgeState;
    int irq;

    BuildInfo_IgnoreLibraryTag((void *)0x02000c1c);
    irq = OS_DisableIrq();
    if (service->flags & CARD_FLAG_BUSY) {
        do {
            OS_SleepThread(&service->busyQueue);
        } while (service->flags & CARD_FLAG_BUSY);
    }
    service->flags |= CARD_FLAG_BUSY;
    service->callback = callback;
    service->callbackArg = arg;
    OS_RestoreIrq(irq);
    service->source = src;
    service->dest = dst;
    service->remaining = length;
    service->backupRequest = type;
    service->backupTries = retry;
    service->backupMode = mode;
    if (async != 0) {
        CARDi_SetTask(CARDi_RequestStreamCommandCore);
        return 1;
    }
    gCartridgeState.requestThread = gOsThreadInfo.current;
    CARDi_RequestStreamCommandCore(service);
    if (service->request->result == 0) {
        return 1;
    }
    return 0;
}
