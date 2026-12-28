#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>
#include <nitro/pxi.h>
#include "../game/card_service.h"

int CARDi_Request(CardService *service, int command, int count) {
    int saved;
    int result;

    if (!(service->flags & CARD_FLAG_SETUP_BEGUN)) {
        service->flags |= CARD_FLAG_SETUP_BEGUN;
        while (!PXI_IsCallbackReady(11, 1)) {
            OS_SpinWait(100);
        }
        CARDi_Request(service, 0, 1);
    }
    DC_FlushRange(service->request, sizeof(CardRequest));
    DC_WaitWriteBufferEmpty();
    do {
        service->requestNumber = command;
        service->flags |= CARD_FLAG_REQUEST_SENT;
        while (PXI_SendWordByFifo(11, command, 1) < 0) {}
        if (command == 0) {
            int request = (int)service->request;
            while (PXI_SendWordByFifo(11, request, 1) < 0) {}
        }
        saved = OS_DisableIrq();
        while (service->flags & CARD_FLAG_REQUEST_SENT) {
            OS_SleepThread(0);
        }
        OS_RestoreIrq(saved);
        DC_InvalidateRange(service->request, sizeof(CardRequest));
        result = service->request->result;
    } while (result == 4 && --count > 0);
    return result == 0;
}
