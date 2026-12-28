#include <nitro/os_time.h>
#include <nitro/wcm.h>

#include "../game/dwc_session.h"
#include "../game/library_objects.h"

extern int DwcAp_GetConnectFlags(DwcApWork *work);
extern int DwcAp_SelectModeFlags(DwcApWork *work);
extern int WCM_ConnectAsync(WcmBssDesc *bssDesc, WepOptions *wep, unsigned int flags);

/* Try up to three times. On connection, start the timer for the next step. */
int DwcAp_TryConnect(DwcApWork *work) {
    int state = WCM_GetPhase();
    DwcApFound *network = &work->found[work->joinIndex];
    int flags;

    if (state == WCM_PHASE_IDLE) {
        flags = DwcAp_SelectModeFlags(work);
        work->unkd14[1]++;
        if (work->unkd14[1] > 3) {
            work->unkd14[1] = 0;
            work->foundState[work->joinIndex].result = 1;
            return 9;
        }
        if (work->unkd14[1] != 1) {
            if (work->unkd14[0] == 1) {
                work->unkd0b = 0;
            } else if (work->unkd14[0] == 2) {
                work->unkd14[1] = 0;
                work->foundState[work->joinIndex].result = 3;
                return 9;
            } else if (work->unkd14[0] == 3) {
                work->unkd14[1] = 0;
                work->foundState[work->joinIndex].result = 4;
                return 9;
            } else if (work->unkd14[1] == 3) {
                work->unkd0b = 0;
            }
        }
        WCM_ConnectAsync(network, &work->wep, flags | DwcAp_GetConnectFlags(work));
    } else if (state == WCM_PHASE_CONNECTED) {
        work->unkd14[1] = 0;
        work->tick = OS_GetTick();
        return 10;
    }
    return 8;
}
