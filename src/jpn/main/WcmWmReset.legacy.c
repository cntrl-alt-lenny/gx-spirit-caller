#include "../game/wcm_state.h"
#include "../game/wireless_scan.h"
#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

void WcmWmReset(void) {
    int r = gWcmWork->resetting;

    if (r != 0) {
        return;
    }
    gWcmWork->resetting = 1;
    r = WM_Reset(WcmWcmbReset);
    if (r == WM_ERRCODE_OPERATING) {
        return;
    }
    WcmSetPhase(WCM_PHASE_FATAL);
    WcmNotify(WCM_RESULT_FATAL, 0, 0, 1552);
}
