#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_LeaveAossSearch(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    if (gOv004_AossFound == 0) {
        if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
            return;
        }
    }
    if (Ov004_IsButtonBarNotClosing() == 0) {
        return;
    }
    Ov004_EndAoss(gOv004_AossFound != 0);
    Ov004_HideWaitIcon();
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    if (gOv004_AossFound == 0) {
        Ov004_CloseTopMessage();
        Ov004_HideLayers(UI_TOP, UI_BG0);
    }
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    if (gOv004_AossFound == 0) {
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenSlotMenu);
    } else {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenAossDone);
    }
}
