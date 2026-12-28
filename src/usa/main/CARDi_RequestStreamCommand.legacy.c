#include "../game/card_service.h"

#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern void func_02000b60(void *unused);
extern void CARDi_SetTask(void (*task)(CardService *service));
extern void CARDi_RequestStreamCommandCore(CardService *core);


typedef struct {
    int pad0;
    OSThread *f4;
} Other;

extern Other gOsThreadInfo;

int CARDi_RequestStreamCommand(unsigned int src, unsigned int dst, unsigned int length,
    void (*callback)(void *), void *arg, int async, int type, int retry, int mode) {
    CardService *const p = &gCartridgeState;
    int irq;

    func_02000b60((void *)0x02000c1c);
    irq = OS_DisableIrq();
    if (p->flags & 4) {
        do {
            OS_SleepThread(&p->busyQueue);
        } while (p->flags & 4);
    }
    p->flags |= 4;
    p->callback = callback;
    p->callbackArg = arg;
    OS_RestoreIrq(irq);
    p->source = src;
    p->dest = dst;
    p->remaining = length;
    p->backupRequest = type;
    p->backupTries = retry;
    p->backupMode = mode;
    if (async != 0) {
        CARDi_SetTask(CARDi_RequestStreamCommandCore);
        return 1;
    }
    gCartridgeState.requestThread = gOsThreadInfo.f4;
    CARDi_RequestStreamCommandCore(p);
    if (p->request->result == 0) {
        return 1;
    }
    return 0;
}
