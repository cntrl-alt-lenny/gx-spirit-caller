#include "../game/dwc_ap_scan.h"
#include "../game/network_tables.h"
#include <nitro/os_time.h>

typedef unsigned long long u64;
#include "../game/dwc_session.h"
#include "../game/library_objects.h"

extern u64 _ll_udiv(u64, u64);

/* Move on after a match or 150 ms. Try all candidates before changing channel. */
int DwcAp_UpdateSlotSearch(DwcApWork *work) {
    if (_ll_udiv((OS_GetTick() - work->tick) << 6, 33514) >= 150 ||
        work->candidates[work->candidate].searchState == 1) {
        work->candidates[work->candidate].searchState = 0;
        work->candidate++;
        if (work->candidateCount <= work->candidate) {
            work->attemptIndex++;
            work->candidate = 0;
            work->channel = DwcAp_GetNthSeenChannelIndex(work->attemptIndex);
        }
        if (work->channel < 0) {
            work->attemptIndex = 0;
            return DwcAp_AdvanceSearch(work, 5);
        }
        work->tick = OS_GetTick();
        DwcAp_StartSearch(gWcmAnyBssid, work->candidates[work->candidate].ssid, work->channel,
                          WCM_OPTION_SET_UNK100000 | WCM_OPTION_UNK100000);
    }
    return 5;
}

