#include "../game/pxi_callbacks.h"
#include "../game/sound_commands.h"
#include <nitro/os_time.h>
#include <nitro/pxi.h>

void InitPXI(void) {
    PXI_SetFifoRecvCallback(7, PxiFifoCallback);
    if (IsCommandAvailable() == 0) {
        return;
    }
    if (PXI_IsCallbackReady(7, 1) != 0) {
        return;
    }
    do {
        OS_SpinWait(100);
    } while (PXI_IsCallbackReady(7, 1) == 0);
}
