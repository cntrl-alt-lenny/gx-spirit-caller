#include "ov004_wifi.h"
#include "../game/dwc_session.h"

extern const DwcLinkSettings gOv004_ConnectionTestParams;
extern int DwcAp_InitConnection(DwcLinkSettings *settings);
extern void DwcAp_CopyTestSettings(int index, void *page);

void Ov004_StartConnectionTest(void) {
    WifiProfile *settings = Ov004_GetProfile();
    /* What led to the test: 0 the slot's settings screen (its settings are not saved yet), 1 a
     * set-up that saved them (access point list, AOSS, WARP), 2 the USB connector. */
    int source;
    DwcLinkSettings params;

    Copy32(&gOv004_ConnectionTestParams, &params, sizeof(params));
    Ov004_GetScreenArgs(0, &source);
    if (source == 2) {
        params.unk0a = 4;
    } else {
        params.unk0a = settings->slot + 1;
    }
    if (DwcAp_InitConnection(&params) == 0) {
        OS_HaltForever();
    }
    if (source == 0) {
        DwcAp_CopyTestSettings(settings->slot, settings);
    }
    Ov004_AddTask(UI_TASKS_FRAME, Ov004_CheckConnectionTest, 0, UI_TASK_PRIORITY);
}
