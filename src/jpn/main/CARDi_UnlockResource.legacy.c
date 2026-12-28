/* CARDi_UnlockResource: undoes one CARDi_LockResource. The last one frees the card and wakes the
 * threads that wait for it. */
#include "../game/card_service.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern void OS_HaltForever(void);

void CARDi_UnlockResource(int lockId, int resource) {
    CardService *service = &gCartridgeState;
    int saved = OS_DisableIrq();

    if (service->holderId != lockId || service->lockDepth == 0) {
        OS_HaltForever();
    } else {
        if (service->resource != resource) {
            OS_HaltForever();
        }
        service->lockDepth -= 1;
        if (service->lockDepth == 0) {
            service->holderId = CARD_NO_HOLDER;
            service->resource = CARD_RESOURCE_NONE;
            OS_WakeupThread(&service->lockQueue);
        }
    }

    service->request->result = 0;
    OS_RestoreIrq(saved);
}
