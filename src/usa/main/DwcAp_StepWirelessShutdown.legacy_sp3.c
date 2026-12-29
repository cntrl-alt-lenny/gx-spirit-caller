/* Style B epilogue with a pure-padding sub sp,#4 (no r3 spill, no real local) => legacy_sp3 routing. */
#include "../game/dwc_ap.h"
#include "../game/wireless_scan.h"
#include <nitro/wcm.h>

int DwcAp_StepWirelessShutdown(void) {
    int v = WCM_GetPhase();
    switch (v) {
    case 0:
        return 1;
    case 1:
        WCM_Finish();
        break;
    case 2:
        break;
    case 3:
        WCM_CleanupAsync();
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        WCM_EndSearchAsync();
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        WCM_DisconnectAsync();
        break;
    case 10:
        break;
    case 12:
        WCM_TerminateAsync();
        break;
    case 11:
        DwcAp_RecordError(0);
        return -1;
    default:
        break;
    }
    return 0;
}
