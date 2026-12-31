#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/wireless_scan.h"
#include <nitro/os_time.h>
#include <nitro/wcm.h>

#include "../game/dwc_session.h"
#include "../game/library_objects.h"

/* Try up to three times. On connection, start the timer for the next step. */
int DwcAp_TryConnect(DwcApWork *work) {
    int state = WCM_GetPhase();
    DwcApFound *network = &work->found[work->joinIndex];
    int flags;

    if (state == WCM_PHASE_IDLE) {
        flags = DwcAp_SelectModeFlags(work);
        work->attemptIndex++;
        if (work->attemptIndex > 3) {
            work->attemptIndex = 0;
            work->foundState[work->joinIndex].result = 1;
            return 9;
        }
        if (work->attemptIndex != 1) {
            if (work->connectFailure == 1) {
                work->useConnectOption40000 = 0;
            } else if (work->connectFailure == 2) {
                work->attemptIndex = 0;
                work->foundState[work->joinIndex].result = 3;
                return 9;
            } else if (work->connectFailure == 3) {
                work->attemptIndex = 0;
                work->foundState[work->joinIndex].result = 4;
                return 9;
            } else if (work->attemptIndex == 3) {
                work->useConnectOption40000 = 0;
            }
        }
        WCM_ConnectAsync(network, &work->wep, flags | DwcAp_GetConnectFlags(work));
    } else if (state == WCM_PHASE_CONNECTED) {
        work->attemptIndex = 0;
        work->tick = OS_GetTick();
        return 10;
    }
    return 8;
}
