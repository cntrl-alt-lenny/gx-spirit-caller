#include "game/irq_control.h"
#include "game/pxi_callbacks.h"
#include "game/power.h"

void PMi_WaitBusy(void) {
    while (gPmiWork.busy != 0) {
        if (OS_GetCpsrIrq() == 0x80) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    }
}
