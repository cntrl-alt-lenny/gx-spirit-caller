/* Differs from Europe: the wait reads the answers itself in processor mode 0x12. Europe does so when
 * interrupts are off, whatever the mode. */
#include "../game/system_start.h"
#include "../game/pxi_callbacks.h"
#include "../game/power.h"

void PMi_WaitBusy(void) {
    while (gPmiWork.busy != 0) {
        if (OS_GetProcMode() == 0x12) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    }
}
