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
