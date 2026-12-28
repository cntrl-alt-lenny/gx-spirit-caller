#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

extern WcmWork *gWcmWork;
extern void WcmWcmbReset(WmEvent *event);
extern void WcmNotify(int result, int bssDesc, int detail, int line);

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
