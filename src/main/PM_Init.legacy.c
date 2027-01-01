#include "game/power_state.h"
#include "game/pxi_callbacks.h"
#include "game/shared_work.h"
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

#include <nitro/os_thread.h>
#include "game/power.h"

extern void PMi_CommonCallback(int unused, unsigned int word, int error);

void PM_Init(void) {
    int i;

    if (gPmInitialised != 0) {
        return;
    }
    gPmInitialised = 1;
    gPmiWork.busy = 0;
    gPmiWork.callback = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(PXI_TAG_POWER, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(PXI_TAG_POWER, PMi_CommonCallback);
    for (i = 0; i < 5; i++) {
        gPMi_RegisterReadRequests[i].ready = 0;
    }
    OS_InitMutex(&gPmiMutex);
    gPmLcdOffFrame = FRAME_COUNT;
}
