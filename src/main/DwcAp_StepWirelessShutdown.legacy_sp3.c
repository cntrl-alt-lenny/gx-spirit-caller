/* DwcAp_StepWirelessShutdown: dispatch on WCM_GetPhase()'s state (13-way, 0-12, all
 * cases listed to force jump-table lowering per C-87); most handlers'
 * return values are discarded and the function returns 0, except state
 * 0 (returns 1 with no call) and state 11 (calls DwcAp_RecordError(0) and
 * returns -1). Style B epilogue with a pure-padding sub sp,#4 (no r3
 * spill, no real local) => legacy_sp3 routing. */
#include <nitro/wcm.h>

extern int  WCM_Finish(void);
extern int WCM_CleanupAsync(void);
extern int WCM_EndSearchAsync(void);
extern int WCM_DisconnectAsync(void);
extern int WCM_TerminateAsync(void);
extern void DwcAp_RecordError(int a);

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
