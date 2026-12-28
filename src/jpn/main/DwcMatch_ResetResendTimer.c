#include <nitro/os_time.h>

#include "../game/dwc_match.h"

/* The host was heard from: no pings are open, and the time counts from now. */
void DwcMatch_ResetResendTimer(void) {
    DwcMatchWork *work;

    DWC_MATCH->pingRetries = 0;
    work = DWC_MATCH;
    work->hostSeenTick = OS_GetTick();
}
