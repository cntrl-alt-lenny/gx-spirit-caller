#include "ov004_wifi.h"

extern u8 gOv004_TestSucceeded;

extern int DwcAp_StepShutdown(void);
extern char *DWCi_BACKUPlGetWifi(void);

void Ov004_LeaveConnectionTest(void) {
    WirelessSettings *settings = Ov004_GetSettings();

    if (DwcAp_StepShutdown() == 0) {
        return;
    }
    MI_CpuCopyBytes(DWCi_BACKUPlGetWifi(), settings->pages[0].owner, 0xe);
    MI_CpuCopyBytes(DWCi_BACKUPlGetWifi(), settings->pages[1].owner, 0xe);
    Ov004_HideWaitIcon();
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    if (gOv004_TestSucceeded == 0) {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenTestFailed);
    } else {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenTestDone);
    }
}
