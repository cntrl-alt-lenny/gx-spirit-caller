#include "game/pxi_callbacks.h"
#include "game/sound_commands.h"
#include <nitro/os_time.h>
#include <nitro/pxi.h>

/* Opens the sound channel to the other processor and waits until that side is ready. */
void InitPXI(void) {
    PXI_SetFifoRecvCallback(PXI_TAG_SOUND, PxiFifoCallback);
    if (IsCommandAvailable() == 0) {
        return;
    }
    if (PXI_IsCallbackReady(PXI_TAG_SOUND, 1) != 0) {
        return;
    }
    do {
        OS_SpinWait(100);
    } while (PXI_IsCallbackReady(PXI_TAG_SOUND, 1) == 0);
}
