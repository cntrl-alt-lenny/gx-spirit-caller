#include "../game/pxi_callbacks.h"
#include "../game/power.h"

extern int OS_GetProcMode(void);

void PMi_WaitBusy(void) {
    while (gPmiWork.busy != 0) {
        if (OS_GetProcMode() == 0x12) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    }
}
