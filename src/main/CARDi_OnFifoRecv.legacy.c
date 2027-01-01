/* CARDi_OnFifoRecv: the other processor has finished a request; wakes the thread that waits. */
#include "game/card_service.h"
#include "game/pxi_callbacks.h"
#include <nitro/os_sync.h>

void CARDi_OnFifoRecv(int tag, int data, int flag) {
    if (tag != PXI_TAG_CARD) {
        return;
    }
    if (flag == 0) {
        return;
    }
    /* the casts are needed: without them the code differs */
    ((CardService *)(char *)&gCartridgeState)->flags &= ~CARD_FLAG_REQUEST_SENT;
    OS_WakeupThreadDirect(gCartridgeState.requestThread);
}
