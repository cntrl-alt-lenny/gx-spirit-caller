#include "../game/pxi_callbacks.h"
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

#include <nitro/os_thread.h>
#include "../game/power.h"

extern unsigned short gPmInitialised;
extern OSMutex gPmiMutex;
extern int gPmLcdOffFrame;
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
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, PMi_CommonCallback);
    for (i = 0; i < 5; i++) {
        gPMi_RegisterReadRequests[i].ready = 0;
    }
    OS_InitMutex(&gPmiMutex);
    gPmLcdOffFrame = *(int *)0x027ffc3c;
}
