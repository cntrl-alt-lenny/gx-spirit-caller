#include <nitro/wcm.h>

extern int  WCM_Finish(void);
extern void WCM_CleanupAsync(void);
extern void WCM_EndSearchAsync(void);
extern void WCM_DisconnectAsync(void);
extern void WCM_TerminateAsync(void);
extern void func_0203c80c(int a);

int func_0203db20(void) {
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
        func_0203c80c(0);
        return -1;
    default:
        break;
    }
    return 0;
}
