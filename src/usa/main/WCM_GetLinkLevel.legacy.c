#include "../game/wireless_scan.h"
#include <nitro/os_irq.h>
#include <nitro/wcm.h>

#include "../game/library_objects.h"

int WCM_GetLinkLevel(void) {
    int saved = OS_DisableIrq();
    WcmWork *work = WCMi_GetSystemWork();
    int result = 0;
    if (work != 0 && work->phase == WCM_PHASE_CONNECTED) {
        result = WcmGetLinkLevel();
    }
    OS_RestoreIrq(saved);
    return result;
}
