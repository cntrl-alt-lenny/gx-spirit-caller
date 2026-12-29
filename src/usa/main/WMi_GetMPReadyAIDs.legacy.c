/* The assembly IRQ primitive returns its previous mask in r0. */
#include <nitro/os_cache.h>
#include <nitro/os_irq.h>

#include "../game/wireless_library.h"

int WMi_GetMPReadyAIDs(void) {
    WmStatus *status;
    unsigned short aids;
    int saved;
    saved = OS_DisableIrq();
    if (gWmSystemWork) {
        status = gWmSystemWork->status;
        DC_InvalidateRange(&status->mpReadyAids, 2);
        aids = status->mpReadyAids;
    } else {
        aids = 0;
    }
    OS_RestoreIrq(saved);
    return aids;
}

