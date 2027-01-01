#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>
#include <nitro/pxi.h>
#include "game/card_service.h"
#include "game/pxi_callbacks.h"

#define REQUEST_SET_UP 0  /* sent before the first other one: where the CardRequest lies */
#define RESULT_TRY_AGAIN 4

/* Gives the other processor a request about the card and waits for its answer; up to `count` times
 * while the answer says so. Returns 1 on success. */
int CARDi_Request(CardService *service, int command, int count) {
    int saved;
    int result;

    if (!(service->flags & CARD_FLAG_SETUP_BEGUN)) {
        service->flags |= CARD_FLAG_SETUP_BEGUN;
        while (!PXI_IsCallbackReady(PXI_TAG_CARD, 1)) {
            OS_SpinWait(100);
        }
        CARDi_Request(service, REQUEST_SET_UP, 1);
    }
    DC_FlushRange(service->request, sizeof(CardRequest));
    DC_WaitWriteBufferEmpty();
    do {
        service->requestNumber = command;
        service->flags |= CARD_FLAG_REQUEST_SENT;
        while (PXI_SendWordByFifo(PXI_TAG_CARD, command, 1) < 0) {}
        if (command == REQUEST_SET_UP) {
            int request = (int)service->request;
            while (PXI_SendWordByFifo(PXI_TAG_CARD, request, 1) < 0) {}
        }
        saved = OS_DisableIrq();
        while (service->flags & CARD_FLAG_REQUEST_SENT) {
            OS_SleepThread(0);
        }
        OS_RestoreIrq(saved);
        DC_InvalidateRange(service->request, sizeof(CardRequest));
        result = service->request->result;
    } while (result == RESULT_TRY_AGAIN && --count > 0);
    return result == 0;
}
