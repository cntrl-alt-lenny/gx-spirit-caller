#include "../game/irq_control.h"
#include "../game/pxi_callbacks.h"
#include "../game/system_start.h"
#include <nitro/pxi.h>

extern unsigned short gOsiResetInitDone;

void OS_InitReset(void) {
    if (gOsiResetInitDone) {
        return;
    }
    gOsiResetInitDone = 1;
    PXI_Init();
    while (!PXI_IsCallbackReady(12, 1)) {
    }
    PXI_SetFifoRecvCallback(12, (void (*)(int, unsigned int, int))OSi_CommonCallback);
}
