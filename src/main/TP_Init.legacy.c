#include "game/touch_driver.h"
#include "game/pxi_callbacks.h"
#include <nitro/pxi.h>

/* Wait until the other processor can handle touch requests before installing our callback. */
void TP_Init(void) {
    if (gTpInitialized != 0) {
        return;
    }
    gTpInitialized = 1;
    PXI_Init();
    gTpWork.samplingStatus = 0;
    gTpWork.pendingRequests = 0;
    gTpWork.index = 0;
    gTpWork.callback = 0;
    gTpWork.samples = 0;
    gTpWork.calibrated = 0;
    gTpWork.errors = 0;
    while (PXI_IsCallbackReady(PXI_TAG_TOUCH, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(PXI_TAG_TOUCH, TPi_TpCallback);
}
