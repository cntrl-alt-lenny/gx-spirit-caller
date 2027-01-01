#include "game/os_state.h"
#include "game/irq_control.h"
#include "game/pxi_callbacks.h"
#include "game/system_start.h"
#include <nitro/pxi.h>

void OS_InitReset(void) {
    if (gOsiResetInitDone) {
        return;
    }
    gOsiResetInitDone = 1;
    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_TAG_RESET, 1)) {
    }
    PXI_SetFifoRecvCallback(PXI_TAG_RESET, (void (*)(int, unsigned int, int))OSi_CommonCallback);
}
