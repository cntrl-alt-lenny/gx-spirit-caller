/* CARDi_OnFifoRecv: the other processor has finished a request; wakes the thread that waits. */
#include "../game/card_service.h"
#include <nitro/os_sync.h>

#define CARD_FIFO_TAG 11

void CARDi_OnFifoRecv(int tag, int data, int flag) {
    if (tag != CARD_FIFO_TAG) {
        return;
    }
    if (flag == 0) {
        return;
    }
    /* the casts are needed: without them the code differs */
    ((CardService *)(char *)&gCartridgeState)->flags &= ~CARD_FLAG_REQUEST_SENT;
    OS_WakeupThreadDirect(gCartridgeState.requestThread);
}
