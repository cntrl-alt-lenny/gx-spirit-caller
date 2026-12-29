#include <nitro/os_time.h>

#include "../game/dwc_match.h"

/* Clears the host ping retry count and restarts the timer from the current tick. */
void DwcMatch_ResetHostPingTimer(void) {
    DwcMatchWork *work;

    DWC_MATCH->pingRetries = 0;
    work = DWC_MATCH;
    work->hostSeenTick = OS_GetTick();
}
