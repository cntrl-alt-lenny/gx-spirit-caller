#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_LeaveUsbGrant(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    if (gOv004_UsbGrantResult == 2) {
        if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
            return;
        }
    }
    if (!Ov004_IsButtonBarNotClosing()) {
        return;
    }
    Ov004_StopUsbSearch();
    Ov004_HideWaitIcon();
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    if (gOv004_UsbGrantResult == 2 || gOv004_UsbGrantResult == 3) {
        Ov004_CloseTopMessage();
        Ov004_HideLayers(UI_TOP, UI_BG0);
    }
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    if (gOv004_UsbGrantResult == 2) {
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenConnectionMenu);
    } else if (gOv004_UsbGrantResult == 3) {
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenUsbInsert);
    } else {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenUsbDone);
    }
}
