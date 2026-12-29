#include "../game/dwc_match.h"
#include <nitro/os_time.h>

void DwcMatch_ResetActiveTimer(int keep_start) {
    if (gDwcMatchTimer == 0) {
        return;
    }
    if (gDwcMatchTimer->isEnabled == 0) {
        return;
    }
    gDwcMatchTimer->repliedMask = 0;
    gDwcMatchTimer->expiredMask = 0;
    gDwcMatchTimer->pollCount = 0;
    gDwcMatchTimer->pollTick = OS_GetTick();
    if (keep_start != 0) {
        return;
    }
    gDwcMatchTimer->startTick = OS_GetTick();
}
