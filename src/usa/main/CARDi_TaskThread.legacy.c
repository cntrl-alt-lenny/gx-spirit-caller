/* CARDi_TaskThread: runs what CARDi_SetTask gives it. Never returns. */
#include "../game/card_service.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

void CARDi_TaskThread(void) {
    CardService *service = &gCartridgeState;

    for (;;) {
        int saved = OS_DisableIrq();

        if (!(service->flags & CARD_FLAG_TASK_SET)) {
            do {
                service->requestThread = &service->taskThread;
                OS_SleepThread(0);
            } while (!(service->flags & CARD_FLAG_TASK_SET));
        }
        OS_RestoreIrq(saved);
        service->task(service);
    }
}
