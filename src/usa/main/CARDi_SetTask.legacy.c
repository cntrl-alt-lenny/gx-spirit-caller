#include <nitro/os_sync.h>

#include "../game/card_service.h"

void CARDi_SetTask(void (*task)(CardService *service)) {
    CardService *const c = &gCartridgeState;
    OS_SetThreadPriority(&c->taskThread, c->taskPriority);
    c->requestThread = &c->taskThread;
    c->task = task;
    c->flags |= 8;
    OS_WakeupThreadDirect(&c->taskThread);
}
