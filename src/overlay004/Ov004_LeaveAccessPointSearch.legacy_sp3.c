#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_LeaveAccessPointSearch(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    if (!Ov004_IsButtonBarNotClosing()) {
        return;
    }
    while (!Ov004_StopNetworkScan()) {
    }
    Ov004_HideWaitIcon();
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    Ov004_CloseTopMessage();
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    if (gOv004_AccessPointSearchResult != 1) {
        Ov004_FreeNetworks();
        Ov004_LoadProfile(Ov004_GetProfile()->slot);
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenSlotMenu);
    } else {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreenArgs(0, 0);
        Ov004_SetScreen(Ov004_OpenAccessPoints);
    }
}
