#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include "../game/card_service.h"

extern OSThreadInfo gOsThreadInfo;
extern void func_02000b60(void *unused); /* empty */
extern void OS_HaltForever(void);
extern void CARD_CheckEnabled(void);
extern void Cartridge_SetBackupParameters(int backupType);
extern int CARDi_Request(CardService *p, int command, int count);

/* Sets the kind of the backup memory and reads one byte of it to see that it answers. Returns 1
 * when that read succeeds; the result of the identify request is not looked at. */
int CARD_IdentifyBackup(int type) {
    CardService *service = &gCartridgeState;
    int irq;

    void (*callback)(void *);
    void *argument;

    func_02000b60((void *)0x02000c1c);
    if (type == 0) {
        OS_HaltForever();
    }
    CARD_CheckEnabled();
    irq = OS_DisableIrq();
    if (service->flags & CARD_FLAG_BUSY) {
        do {
            OS_SleepThread(&service->busyQueue);
        } while (service->flags & CARD_FLAG_BUSY);
    }
    service->flags |= CARD_FLAG_BUSY;
    service->callback = 0;
    service->callbackArg = 0;
    OS_RestoreIrq(irq);
    Cartridge_SetBackupParameters(type);
    gCartridgeState.requestThread = gOsThreadInfo.current;
    CARDi_Request(service, CARD_REQUEST_IDENTIFY, 1);
    service->request->source = 0;
    service->request->dest = (unsigned int)service->buffer;
    service->request->size = 1;
    CARDi_Request(service, CARD_REQUEST_READ, 1);
    callback = service->callback;
    argument = service->callbackArg;
    irq = OS_DisableIrq();
    service->flags &= ~(CARD_FLAG_CANCELLED | CARD_FLAG_TASK_SET | CARD_FLAG_BUSY);
    OS_WakeupThread(&service->busyQueue);
    if (service->flags & 0x10) {
        OS_WakeupThreadDirect(&service->taskThread);
    }
    OS_RestoreIrq(irq);
    if (callback != 0) {
        callback(argument);
    }
    return service->request->result == 0;
}
