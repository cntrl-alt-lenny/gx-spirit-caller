#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include "../game/card_service.h"

extern void func_02000b60(void *unused); /* empty */
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size); /* copies bytes */
extern int CARD_GetBackupSectorSize(void);
extern int CARDi_Request(CardService *p, int command, int count);

/* Carries out the backup operation that CARDi_RequestStreamCommand set up, in pieces no larger
 * than the buffer, or than a sector for request 11. Then calls the callback. */
void CARDi_RequestStreamCommandCore(CardService *service) {
    int request = service->backupRequest;
    int mode = service->backupMode;
    int tries = service->backupTries;
    unsigned int limit = sizeof(service->buffer);
    unsigned int size;

    func_02000b60((void *)0x02000c1c);
    if (request == 11) {
        limit = CARD_GetBackupSectorSize();
    }
    do {
        size = service->remaining;
        if (limit < size) {
            size = limit;
        }
        service->request->size = size;
        if (service->flags & CARD_FLAG_CANCELLED) {
            service->flags &= ~CARD_FLAG_CANCELLED;
            service->request->result = CARD_RESULT_CANCELLED;
            break;
        }
        switch (mode) {
        case CARD_MODE_READ:
            DC_InvalidateRange(service->buffer, size);
            service->request->source = service->source;
            service->request->dest = (unsigned int)service->buffer;
            break;
        case CARD_MODE_WRITE:
        case CARD_MODE_WRITE_VERIFY:
            MI_CpuCopyBytes((const void *)service->source, service->buffer, size);
            DC_FlushRange(service->buffer, size);
            DC_WaitWriteBufferEmpty();
            service->request->source = (int)service->buffer;
            service->request->dest = service->dest;
            break;
        case CARD_MODE_DIRECT:
            service->request->source = service->source;
            service->request->dest = service->dest;
            break;
        }
        if (!CARDi_Request(service, request, tries)) {
            break;
        }
        if (mode == CARD_MODE_WRITE_VERIFY) {
            if (!CARDi_Request(service, CARD_REQUEST_VERIFY, 1)) {
                break;
            }
        } else if (mode == CARD_MODE_READ) {
            MI_CpuCopyBytes(service->buffer, (void *)service->dest, size);
        }
        service->source += size;
        service->dest += size;
        service->remaining -= size;
    } while (service->remaining != 0);
    {
        void (*callback)(void *) = service->callback;
        void *argument;
        int irq;

        argument = service->callbackArg;
        irq = OS_DisableIrq();
        service->flags &= ~(CARD_FLAG_CANCELLED | CARD_FLAG_TASK_SET | CARD_FLAG_BUSY);
        OS_WakeupThread(&service->busyQueue);
        if (service->flags & 0x10) {
            OS_WakeupThreadDirect(&service->taskThread);
        }
        OS_RestoreIrq(irq);
        if (callback) {
            callback(argument);
        }
    }
}
