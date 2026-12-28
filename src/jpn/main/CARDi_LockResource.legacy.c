/* CARDi_LockResource: takes the card for the ROM or the backup memory, and waits while another lock
 * number has it. The holder can lock it again, but only for the same resource. */
#include "../game/card_service.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern void OS_HaltForever(void);

void CARDi_LockResource(int lockId, int resource) {
    CardService *const service = &gCartridgeState;
    int saved = OS_DisableIrq();
    int holder = service->holderId;

    if (holder == lockId) {
        if (service->resource != resource) {
            OS_HaltForever();
        }
    } else {
        if (service->holderId != CARD_NO_HOLDER) {
            do {
                OS_SleepThread(&service->lockQueue);
            } while (service->holderId != CARD_NO_HOLDER);
        }
        service->holderId = lockId;
        service->resource = resource;
    }
    service->lockDepth++;
    service->request->result = 0;
    OS_RestoreIrq(saved);
}
